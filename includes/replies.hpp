#pragma once

#include <string>
#include "client.hpp"

inline std::string reply(Client *c, const std::string &code, const std::string &text) {
    std::string nick = c->getNickname().empty() ? "*" : c->getNickname(); //nick is "*" by default
    return ":" "ircserv" " " + code + " " + nick + " " + text + "\r\n";
}
