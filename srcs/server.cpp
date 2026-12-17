#include "../includes/server.hpp"
#include "../includes/commands.hpp"

volatile sig_atomic_t g_running = 1;

Server::Server(int port, const std::string &password) : port(port), password(password), srvSocket(-1) {}

Server::~Server() {
    for (std::map<int, Client *>::iterator it = clients.begin(); it != clients.end(); ++it) {
        close(it->first);
        delete it->second;
    }
    for (std::map<std::string, Channel *>::iterator it = channels.begin(); it != channels.end(); ++it)
        delete it->second;
    if (srvSocket >= 0)
        close(srvSocket);
}

//notify users and leave all channels and mark dead and actual close/delete happens in reapDead()
void Server::disconnect(Client *c, const std::string &reason) {
    if (c->isDead())
        return;

    std::string msg = ":" + c->getPrefix() + " QUIT :" + reason + "\r\n";
    std::vector<Client *> peers = getPeers(c);
    for (size_t i = 1; i < peers.size(); i++) // peers[0] is c
        peers[i]->appendToOutbuf(msg);

    for (std::map<std::string, Channel *>::iterator it = channels.begin(); it != channels.end();) {
        it->second->removeMember(c);
        it->second->uninvite(c);
        if (it->second->size() == 0) {
            delete it->second;
            channels.erase(it++);
        } else
            ++it;
    }
    c->getOutbuf().clear();
    c->setDead(true);
}

void Server::acceptClients() {
    while (true) {
        sockaddr_in addr;
        socklen_t len = sizeof(addr);
        int fd = accept(srvSocket, (sockaddr *)&addr, &len);
        if (fd < 0)
            break;
        if (fcntl(fd, F_SETFL, O_NONBLOCK) < 0) {
            close(fd);
            continue;
        }
        Client *c = new Client(fd);
        c->setHostname(inet_ntoa(addr.sin_addr));
        clients[fd] = c;
        std::cout << "Client connected (fd " << fd << ")" << std::endl;
    }
}

void Server::handleRead(Client *c) {
    char buf[512];
    ssize_t bytes = recv(c->getFd(), buf, sizeof(buf), 0);

    if (bytes == 0) {
        std::cout << "Client disconnected (fd " << c->getFd() << ")" << std::endl;
        disconnect(c, "Connection closed");
        return;
    }
    // std::cout << bytes << "\n";
    if (bytes < 0)
        return;

    std::string &in = c->getInbuf();
    in.append(buf, bytes);

    size_t pos;
    while (!c->isDead() && (pos = in.find('\n')) != std::string::npos) {
        if (pos + 1 > 512) {
            disconnect(c, "input line too long");
            return;
        }
        std::string line = in.substr(0, pos);
        in.erase(0, pos + 1);
        if (!line.empty() && line[line.size() - 1] == '\r')
            line.erase(line.size() - 1);
        if (!line.empty())
            handleLine(c, line);
    }
    if (!c->isDead() && in.size() > 512)
        disconnect(c, "Input line too long");
}

void Server::flush(Client *c) {
    std::string &out = c->getOutbuf();
    ssize_t n = send(c->getFd(), out.data(), out.size(), 0);
    if (n > 0)
        out.erase(0, n);
}

void Server::init() {
    srvSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (srvSocket < 0)
        throw std::runtime_error(std::string("socket: ") + strerror(errno));

    int opt = 1;
    if (setsockopt(srvSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
        throw std::runtime_error(std::string("setsockopt: ") + strerror(errno));

    sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(srvSocket, (sockaddr *)&addr, sizeof(addr)) < 0)
        throw std::runtime_error(std::string("bind: ") + strerror(errno));
    if (listen(srvSocket, SOMAXCONN) < 0)
        throw std::runtime_error(std::string("listen: ") + strerror(errno));
    if (fcntl(srvSocket, F_SETFL, O_NONBLOCK) < 0)
        throw std::runtime_error(std::string("fcntl: ") + strerror(errno));
}

void Server::start() {
    std::cout << "Server listening on port " << port << std::endl;

    while (g_running) {
        //starting from 1 cuz pfds[0] is for listening socket, then one entry per client
        std::vector<pollfd> pfds(1);
        pfds[0].fd = srvSocket;
        pfds[0].events = POLLIN;
        for (std::map<int, Client *>::iterator it = clients.begin(); it != clients.end(); ++it) {
            pollfd p;
            p.fd = it->first;
            p.events = POLLIN;
            if (!it->second->getOutbuf().empty())
                p.events |= POLLOUT;
            p.revents = 0;
            pfds.push_back(p);
        }

        if (poll(&pfds[0], pfds.size(), -1) < 0) {
            if (errno == EINTR)
                continue;
            throw std::runtime_error(std::string("poll: ") + strerror(errno));
        }

        for (size_t i = 1; i < pfds.size(); i++) {
            Client *c = clients[pfds[i].fd];
            short ev = pfds[i].revents;
            if (!ev || c->isDead())
                continue;
            if (ev & (POLLERR | POLLNVAL)) {
                disconnect(c, "Connection error");
                continue;
            }
            if (ev & (POLLIN | POLLHUP))
                handleRead(c);
            if ((ev & POLLOUT) && !c->isDead())
                flush(c);
        }
        reapDead();
        if (pfds[0].revents & POLLIN)
            acceptClients();
    }
}
