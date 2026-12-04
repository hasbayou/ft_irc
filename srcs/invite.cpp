#include "../includes/commands.hpp"

void Cmd::invite(Client *c, Args &a, Server &srv) {
    if (!need(c, a, 2, "INVITE"))
        return;
    Channel *ch = joinedChannel(c, a[1], srv);
    if (!ch)
        return;
    if (ch->isInviteOnly() && !ch->isOperator(c))
        return c->appendToOutbuf(reply(c, "482", ch->getName() + " :You're not channel operator"));
    Client *t = srv.getClientByNick(a[0]);
    if (!t)
        return c->appendToOutbuf(reply(c, "401", a[0] + " :No such nick/channel"));
    if (ch->hasMember(t))
        return c->appendToOutbuf(reply(c, "443", t->getNickname() + " " + ch->getName() + " :is already on channel"));

    ch->invite(t);
    c->appendToOutbuf(reply(c, "341", t->getNickname() + " " + ch->getName()));
    t->appendToOutbuf(":" + c->getPrefix() + " INVITE " + t->getNickname() + " " + ch->getName() + "\r\n");
}