*This project has been created as part of the 42 curriculum by <login1>, <login2>.*

# ft_irc

## Description

ft_irc is an IRC (Internet Relay Chat) server written in C++98. Clients connect over TCP with the server password, register with a nickname and a username, join channels, and send messages to a channel or directly to another user. Channel operators can kick and invite users, set the topic, and change the channel's modes.

The server follows RFC 2812 for the message format and the numeric replies, so a regular IRC client can connect to it.

How it works:

- One `poll()` loop handles every socket: the listening socket and all clients. All sockets are non-blocking and nothing is forked.
- Incoming data is buffered per client until a full line (ending in `\n` or `\r\n`) has arrived, so commands split across several packets are put back together before they run.
- Outgoing messages are queued per client and only sent when `poll()` reports that the socket is writable.
- The first user to join a channel becomes its operator.

### Supported commands

| Command | What it does |
|---|---|
| `PASS <password>` | Gives the connection password (must come before `NICK`/`USER`) |
| `NICK <nickname>` | Sets or changes the nickname |
| `USER <user> <mode> <unused> :<realname>` | Sets the username and real name |
| `JOIN <#channel>[,<#channel>] [<key>[,<key>]]` | Joins channels, creating them if needed |
| `PRIVMSG <target>[,<target>] :<text>` | Sends a message to a channel or a user |
| `TOPIC <#channel> [:<topic>]` | Shows or changes the channel topic |
| `INVITE <nickname> <#channel>` | Invites a user to a channel |
| `KICK <#channel> <nick>[,<nick>] [:<reason>]` | Removes users from a channel (operators only) |
| `MODE <#channel> [<modes> [<params>]]` | Shows or changes channel modes (operators only) |
| `PING <token>` | Answered with `PONG` |
| `QUIT [:<message>]` | Disconnects |

Channel modes:

| Mode | Meaning |
|---|---|
| `i` | Invite-only: users need an `INVITE` to join |
| `t` | Only operators can change the topic |
| `k <key>` | Users need the key to join |
| `o <nick>` | Gives or takes operator status |
| `l <number>` | Maximum number of users in the channel |

## Instructions

Build (needs a C++ compiler; uses `-Wall -Wextra -Werror -std=c++98`):

```sh
make
```

Run:

```sh
./ircserv <port> <password>
# example
./ircserv 6667 secret
```

Connect with an IRC client, for example irssi:

```sh
irssi -c 127.0.0.1 -p 6667 -w secret -n alice
```

Or test by hand with `nc` (`-C` sends `\r\n` line endings):

```sh
nc -C 127.0.0.1 6667
PASS secret
NICK alice
USER alice 0 * :Alice
JOIN #test
PRIVMSG #test :hello
```

Other Makefile rules: `make clean` (removes object files), `make fclean` (also removes `ircserv`), `make re` (rebuilds from scratch).

## Resources

- [RFC 2812 – Internet Relay Chat: Client Protocol](https://www.rfc-editor.org/rfc/rfc2812)
- [RFC 2811 – Internet Relay Chat: Channel Management](https://www.rfc-editor.org/rfc/rfc2811)
- [RFC 1459 – Internet Relay Chat Protocol](https://www.rfc-editor.org/rfc/rfc1459) (the original IRC specification)
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)
- `man 2 poll`, `man 2 socket`, `man 2 recv`, `man 2 send`

### How AI was used

- Reviewing the server against RFC 2812 and the subject, to find replies and behaviour that did not match the standard.
- Helping write the `MODE` command (`srcs/mode.cpp`).
- Fixing how a disconnecting client's last messages are sent, so every `send()` goes through `poll()`, and accepting one new client per `poll()` event.

All AI-assisted code was reviewed, tested with irssi and `nc`, and is understood by the team.
