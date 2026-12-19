#include "../includes/commands.hpp"
#include <cstdlib>

//MODE (#channel) (+ or -) (modes) (params) |  modes: i t k o l
void Cmd::mode(Client *c, Args &a, Server &srv) {
    if (!need(c, a, 1, "MODE"))
        return;
    if (a[0].empty() || a[0][0] != '#')
        return;
    Channel *ch = srv.getChannel(a[0]);
    if (!ch)
        return c->appendToOutbuf(reply(c, "403", a[0] + " :No such channel"));
    if (a.size() < 2) //just asking which modes are set
        return c->appendToOutbuf(reply(c, "324", ch->getName() + " " + ch->getModeString(ch->hasMember(c))));
    if (!ch->isOperator(c))
        return c->appendToOutbuf(reply(c, "482", ch->getName() + " :You're not channel operator"));

    char sign = '+', last = 0;
    size_t p = 2;
    std::string modes, params;

    for (size_t i = 0; i < a[1].size(); i++) {
        char m = a[1][i];
        if (m == '+' || m == '-') {
            sign = m;
            continue;
        }
        bool add = (sign == '+');
        bool needsParam = (m == 'o' || (add && (m == 'k' || m == 'l')));
        if (needsParam && (p >= a.size() || a[p].empty()))
            continue; //a mode missing its parameter must be ignored
        std::string arg = needsParam ? a[p++] : "";

        if (m == 'i')
            ch->setInviteOnly(add);
        else if (m == 't')
            ch->setTopicRestricted(add);
        else if (m == 'k')
            ch->setPassword(arg);
        else if (m == 'l') {
            long n = add ? std::strtol(arg.c_str(), NULL, 10) : 0;
            if (add && n <= 0)
                continue;
            ch->setLimit(n);
        }
        else if (m == 'o') {
            Client *t = srv.getClientByNick(arg);
            if (!t) {
                c->appendToOutbuf(reply(c, "401", arg + " :No such nick/channel"));
                continue;
            }
            if (!ch->hasMember(t)) {
                c->appendToOutbuf(reply(c, "441", arg + " " + ch->getName() + " :They aren't on that channel"));
                continue;
            }
            if (add)
                ch->addOperator(t);
            else
                ch->removeOperator(t);
            arg = t->getNickname();
        }
        else {
            c->appendToOutbuf(reply(c, "472", std::string(1, m) + " :is unknown mode char to me for " + ch->getName()));
            continue;
        }
        if (sign != last) //"+i+t" becomes "+it"
            modes += sign;
        last = sign;
        modes += m;
        if (!arg.empty())
            params += " " + arg;
    }
    if (!modes.empty())
        ch->broadcast(":" + c->getPrefix() + " MODE " + ch->getName() + " " + modes + params + "\r\n");
}
