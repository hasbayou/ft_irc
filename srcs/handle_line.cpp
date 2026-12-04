#include "../includes/server.hpp"
#include "../includes/commands.hpp"

void Server::handleLine(Client *c, std::string &line) {
    Args args;
    size_t i = 0;

    if (line[0] == ':') {
        i = line.find(' ');
        if (i == std::string::npos)
            return;
    }
    while (i < line.size()) {
        while (i < line.size() && line[i] == ' ')
            i++;
        if (i >= line.size())
            break;
        if (line[i] == ':') {
            args.push_back(line.substr(i + 1));
            break;
        }
        size_t sp = line.find(' ', i);
        if (sp == std::string::npos)
            sp = line.size();
        args.push_back(line.substr(i, sp - i));
        i = sp;
    }
    if (args.empty())
        return;

    std::string cmd = strToUpper(args[0]);
    args.erase(args.begin());

    if (cmd == "CAP" || cmd == "PONG")
        return;
    else if (cmd == "PASS")
        Cmd::pass(c, args, *this);
    else if (cmd == "NICK")
        Cmd::nick(c, args, *this);
    else if (cmd == "USER")
        Cmd::user(c, args);
    else if (cmd == "QUIT")
        Cmd::quit(c, args, *this);
    else if (cmd == "PING")
        Cmd::ping(c, args);
    else if (!c->isRegistered())
        c->appendToOutbuf(reply(c, "451", ":You have not registered"));
    else if (cmd == "JOIN")
        Cmd::join(c, args, *this);
    else if (cmd == "PRIVMSG")
        Cmd::privmsg(c, args, *this);
    else if (cmd == "KICK")
        Cmd::kick(c, args, *this);
    else if (cmd == "INVITE")
        Cmd::invite(c, args, *this);
    else if (cmd == "TOPIC")
        Cmd::topic(c, args, *this);
    // else if (cmd == "MODE")
    //     Cmd::mode(c, args, *this);
    else
        c->appendToOutbuf(reply(c, "421", cmd + " :Unknown command"));
}
