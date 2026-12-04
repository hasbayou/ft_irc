#include "../includes/commands.hpp"

void Cmd::kick(Client *c, Args &a, Server &srv) {
    if (!need(c, a, 2, "KICK"))
        return;
    Channel *ch = joinedChannel(c, a[0], srv);
    if (!ch)
        return;
    if (!ch->isOperator(c))
        return c->appendToOutbuf(reply(c, "482", ch->getName() + " :You're not channel operator"));

    std::string reason = a.size() > 2 ? a[2] : c->getNickname();
    std::vector<std::string> targets = splitComma(a[1]);
    for (size_t i = 0; i < targets.size(); i++) {
        if (targets[i].empty())
            continue;
        Client *v = srv.getClientByNick(targets[i]);
        if (!v || !ch->hasMember(v)) {
            c->appendToOutbuf(reply(c, "441", targets[i] + " " + ch->getName() + " :They aren't on that channel"));
            continue;
        }
        ch->broadcast(":" + c->getPrefix() + " KICK " + ch->getName() + " " + v->getNickname() + " :" + reason + "\r\n");
        ch->removeMember(v);
    }
    srv.removeChannelIfEmpty(ch);
}