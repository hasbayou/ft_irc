#include "../includes/commands.hpp"
#include <vector>

static void tryRegister(Client *c) {
    if (c->isRegistered() || c->getNickname().empty() || c->getUsername().empty())
        return;
    if (!c->corrPass()) {
        c->appendToOutbuf(reply(c, "464", ":Password incorrect"));
        return;
    }
    c->setRegistered(true);
    c->appendToOutbuf(reply(c, "001", ":Welcome to the Internet Relay Network " + c->getPrefix()));
    c->appendToOutbuf(reply(c, "002", ":Your host is ircserv, running version 1.0"));
    c->appendToOutbuf(reply(c, "003", ":This server was created " __DATE__));
    c->appendToOutbuf(reply(c, "004", "ircserv 1.0 o itkol"));
}

static bool validNick(std::string &n) {
    std::string allowed =  "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "0123456789-[]\\`_^{|}";
    if (n.empty() || n.size() > 30)
        return false;
    if (std::isdigit((unsigned char)n[0]) || n[0] == '-')
        return false;
    return n.find_first_not_of(allowed) == std::string::npos;
}

void Cmd::pass(Client *c, Args &a, Server &srv) {
    if (c->isRegistered())
        return c->appendToOutbuf(reply(c, "462", ":You may not reregister"));
    if (!need(c, a, 1, "PASS"))
        return;
    c->setPass(a[0] == srv.getPassword());
    if (!c->corrPass())
        return c->appendToOutbuf(reply(c, "464", ":Password incorrect"));
    tryRegister(c);
}

void Cmd::nick(Client *c, Args &a, Server &srv) {
    if (a.empty())
        return c->appendToOutbuf(reply(c, "431", ":No nickname given"));
    std::string &nn = a[0];
    if (!validNick(nn))
        return c->appendToOutbuf(reply(c, "432", nn + " :Erroneous nickname"));
    Client *other = srv.getClientByNick(nn);
    if (other && other != c)
        return c->appendToOutbuf(reply(c, "433", nn + " :Nickname is already in use"));
    if (!c->isRegistered()) {
        c->setNickname(nn);
        return tryRegister(c);
    }
    std::string msg = ":" + c->getPrefix() + " NICK :" + nn + "\r\n";
    std::vector<Client *> peers = srv.getPeers(c);
    c->setNickname(nn);
    for (size_t i = 0; i < peers.size(); i++)
        peers[i]->appendToOutbuf(msg);
}

void Cmd::user(Client *c, Args &a) {
    if (c->isRegistered())
        return c->appendToOutbuf(reply(c, "462", ":You may not reregister"));
    if (!need(c, a, 4, "USER"))
        return;
    c->setUsername(a[0]);
    c->setRealname(a[3]);
    tryRegister(c);
}

void Cmd::quit(Client *c, Args &a, Server &srv) {
    std::string reason = a.empty() ? "Client quit" : a[0];
    c->appendToOutbuf("ERROR :Closing Link: " + c->getHostname() + " (" + reason + ")\r\n");
    srv.disconnect(c, reason);
}

void Cmd::ping(Client *c, Args &a) {
    if (need(c, a, 1, "PING"))
        c->appendToOutbuf(":ircserv PONG ircserv :" + a[0] + "\r\n");
}

void Cmd::topic(Client *c, Args &a, Server &srv) {
    if (!need(c, a, 1, "TOPIC"))
        return;
    Channel *ch = joinedChannel(c, a[0], srv);
    if (!ch)
        return;
    if (a.size() < 2) //viewing is always allowed, +t only restricts changing it
        return sendTopic(c, ch);
    if (ch->isTopicRestricted() && !ch->isOperator(c))
        return c->appendToOutbuf(reply(c, "482", ch->getName() + " :You're not channel operator"));
    ch->setTopic(a[1]);
    ch->broadcast(":" + c->getPrefix() + " TOPIC " + ch->getName() + " :" + a[1] + "\r\n");
}
