#include "../includes/server.hpp"

std::string strToLower(const std::string &s) {
    std::string r = s;
    for (size_t i = 0; i < r.size(); i++)
        r[i] = tolower(r[i]);
    return r;
}

std::string strToUpper(const std::string &s) {
    std::string r = s;
    for (size_t i = 0; i < r.size(); i++)
        r[i] = toupper(r[i]);
    return r;
}

std::vector<std::string> splitComma(const std::string &s) {
    std::vector<std::string> out;
    size_t start = 0, pos;
    while ((pos = s.find(',', start)) != std::string::npos) {
        out.push_back(s.substr(start, pos - start));
        start = pos + 1;
    }
    out.push_back(s.substr(start));
    return out;
}

Channel *Server::createChannel(const std::string &name) {
    Channel *ch = new Channel(name);
    channels[strToLower(name)] = ch;
    return ch;
}

void Server::removeChannelIfEmpty(Channel *ch) {
    if (ch && ch->size() == 0) {
        channels.erase(strToLower(ch->getName()));
        delete ch;
    }
}

const std::string &Server::getPassword() const {
    return password;
}

Channel *Server::getChannel(const std::string &name) {
    std::map<std::string, Channel *>::iterator it = channels.find(strToLower(name));
    return it == channels.end() ? NULL : it->second;
}

Client *Server::getClientByNick(const std::string &nick) {
    if (nick.empty()) //otherwise it would match clients that havent sent NICK yet
        return NULL;
    std::string low = strToLower(nick);
    for (std::map<int, Client *>::iterator it = clients.begin(); it != clients.end(); ++it) {
        Client *c = it->second;
        if (!c->isDead() && strToLower(c->getNickname()) == low)
            return c;
    }
    return NULL;
}

//the client itself + everyone sharing channels with them
std::vector<Client *> Server::getPeers(Client *c) {
    std::vector<Client *> peers(1, c);
    for (std::map<std::string, Channel *>::iterator it = channels.begin(); it != channels.end(); ++it) {
        if (!it->second->hasMember(c))
            continue;
        const std::vector<Client *> members = it->second->getMembers();
        for (size_t i = 0; i < members.size(); i++)
            if (std::find(peers.begin(), peers.end(), members[i]) == peers.end())  // no duplicates
                peers.push_back(members[i]);
    }
    return peers;
}

void Server::reapDead() {
    for (std::map<int, Client *>::iterator it = clients.begin(); it != clients.end();) {
        if (it->second->isDead() && it->second->getOutbuf().empty()) { //wait until the goodbye is sent
            close(it->first);
            delete it->second;
            clients.erase(it++);
        } else
            ++it;
    }
}