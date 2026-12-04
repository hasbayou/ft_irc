#include "../includes/commands.hpp"

void Cmd::privmsg(Client *c, Args &a, Server &srv) {
    if (a.empty())
        return c->appendToOutbuf(reply(c, "411", ":No recipient given (PRIVMSG)"));
    if (a.size() < 2 || a[1].empty())
        return c->appendToOutbuf(reply(c, "412", ":No text to send"));
    std::vector<std::string> targets = splitComma(a[0]);
    for (size_t i = 0; i < targets.size(); i++) {
        std::string &t = targets[i];
        if (t.empty())
            continue;
        if (t[0] == '#') {
            Channel *ch = srv.getChannel(t);
            if (!ch)
                c->appendToOutbuf(reply(c, "403", t + " :No such channel"));
            else if (!ch->hasMember(c))
                c->appendToOutbuf(reply(c, "404", ch->getName() + " :Cannot send to channel"));
            else
                ch->broadcast(":" + c->getPrefix() + " PRIVMSG " + ch->getName() + " :" + a[1] + "\r\n", c); 
        } else {
            Client *r = srv.getClientByNick(t);
            if (!r)
                c->appendToOutbuf(reply(c, "401", t + " :No such nick/channel"));
            else
                r->appendToOutbuf(":" + c->getPrefix() + " PRIVMSG " + r->getNickname() + " :" + a[1] + "\r\n");
        }
    }
}