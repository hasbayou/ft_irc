#include "../includes/commands.hpp"

static bool isValidChannelName(const std::string &name) {
    return name.size() > 1 && name.size() <= 50 && name[0] == '#'
        && name.find_first_of(" ,\a") == std::string::npos;
}

static std::string joinError(Client *c, Channel *ch, std::string &key) {
    if (ch->getLimit() > 0 && ch->size() >= ch->getLimit())
        return reply(c, "471", ch->getName() + " :Cannot join channel (+l)");
    if (ch->isInviteOnly() && !ch->isInvited(c))
        return reply(c, "473", ch->getName() + " :Cannot join channel (+i)");
    if (ch->hasKey() && key != ch->getPassword())
        return reply(c, "475", ch->getName() + " :Cannot join channel (+k)");
    return "";
}

void Cmd::join(Client *c, Args &a, Server &srv) {
    if (!need(c, a, 1, "JOIN"))
        return;
    std::vector<std::string> chansToJoin = splitComma(a[0]);
    std::vector<std::string> keys;
    if (a.size() > 1)
        keys = splitComma(a[1]);

    for (size_t i = 0; i < chansToJoin.size(); i++) {
        std::string &name = chansToJoin[i];
        std::string key = i < keys.size() ? keys[i] : "";

        if (name.empty())
            continue;
        if (!isValidChannelName(name)) {
            c->appendToOutbuf(reply(c, "403", name + " :No such channel"));
            continue;
        }

        Channel *ch = srv.getChannel(name);
        bool created = (ch == NULL);
        if (created)
            ch = srv.createChannel(name);
        else if (ch->hasMember(c))
            continue;
        else {
            std::string err = joinError(c, ch, key);
            if (!err.empty()) {
                c->appendToOutbuf(err);
                continue;
            }
        }

        ch->addMember(c);
        ch->uninvite(c);
        if (created)
            ch->addOperator(c);
        ch->broadcast(":" + c->getPrefix() + " JOIN " + ch->getName() + "\r\n");
        sendTopic(c, ch);
        c->appendToOutbuf(reply(c, "353", "= " + ch->getName() + " :" + ch->namesList()));
        c->appendToOutbuf(reply(c, "366", ch->getName() + " :End of /NAMES list"));
    }
}