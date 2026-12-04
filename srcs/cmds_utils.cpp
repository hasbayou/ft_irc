#include "../includes/commands.hpp"

bool need(Client *c, const Args &a, size_t n, const char *cmd) {
    if (a.size() >= n)
        return true;
    c->appendToOutbuf(reply(c, "461", std::string(cmd) + " :Not enough parameters"));
    return false;
}

Channel *joinedChannel(Client *c, std::string &name, Server &srv) {
    Channel *ch = srv.getChannel(name);
    if (!ch)
        c->appendToOutbuf(reply(c, "403", name + " :No such channel"));
    else if (!ch->hasMember(c)) {
        c->appendToOutbuf(reply(c, "442", ch->getName() + " :You're not on that channel"));
        return NULL;
    }
    return ch;
}

void sendTopic(Client *c, Channel *ch) {
    if (ch->getTopic().empty())
        c->appendToOutbuf(reply(c, "331", ch->getName() + " :No topic is set"));
    else
        c->appendToOutbuf(reply(c, "332", ch->getName() + " :" + ch->getTopic()));
}