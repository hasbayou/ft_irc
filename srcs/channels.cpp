#include "../includes/channels.hpp"

static bool contains(std::vector<Client *> &v, Client *c) {
    return std::find(v.begin(), v.end(), c) != v.end();
}

static void addUnique(std::vector<Client *> &v, Client *c) {
    if (!contains(v, c))
        v.push_back(c);
}

static void removeFrom(std::vector<Client *> &v, Client *c) {
    std::vector<Client*>::iterator it = std::find(v.begin(), v.end(), c);
    if (it != v.end())
        v.erase(it);
}

bool Channel::hasMember(Client *c) { return contains(members, c); }
bool Channel::isOperator(Client *c) { return contains(operators, c); }
bool Channel::isInvited(Client *c) { return contains(invited, c); }

void Channel::addMember(Client *c) { addUnique(members, c); }
void Channel::addOperator(Client *c) { addUnique(operators, c); }
void Channel::removeOperator(Client *c) { removeFrom(operators, c); }
void Channel::invite(Client *c) { addUnique(invited, c); }
void Channel::uninvite(Client *c) { removeFrom(invited, c); }

void Channel::removeMember(Client *c) {
    removeFrom(members, c);
    removeFrom(operators, c);
    removeFrom(invited, c);
}

void Channel::broadcast(const std::string &msg, Client *except) {
    for (size_t i = 0; i < members.size(); i++)
        if (members[i] != except)
            members[i]->appendToOutbuf(msg);
}

std::string Channel::getModeString(bool showParams) {
    std::ostringstream modes;
    std::ostringstream params;

    modes << '+';
    if (inviteOnly)
        modes << 'i';
    if (topicRestricted)
        modes << 't';
    if (hasKey()) {
        modes << 'k';
        if (showParams)
            params << ' ' << key;
    }
    if (limit > 0) {
        modes << 'l';
        if (showParams)
            params << ' ' << limit;
    }
    return modes.str() + params.str();
}

std::string Channel::namesList() {
    std::string out;

    for (size_t i = 0; i < members.size(); i++) {
        if (i > 0)
            out += ' ';
        if (isOperator(members[i]))
            out += '@';
        out += members[i]->getNickname();
    }
    return out;
}