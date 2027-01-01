#ifndef CLIENT_NAMES_H
#define CLIENT_NAMES_H

// ANVIL: added. The names and clan tags one client's game has, which it takes
// only from svc_configclient, never from a snapshot. Upstream numbers these
// messages for all clients at once. Each client has its own numbers here, so
// one of them can be sent another name for a player. Kept free of engine
// headers so tests can include it.

#include <string.h>

#define MAX_CONFIGDATACACHE 4096
// The game reads 32 letters, and prints an error for the last of them.
#define SHOWN_NAME_BYTES 32
// The game still draws a name for a snapshot or two after its last one.
#define SHOWN_NAME_HOLD_MSEC 250
// A client that stops acknowledging gets every message again each snapshot.
#define MAX_UNACKED_SHOWN_NAMES 32

typedef struct
{
	int sequence; // The last message's number. The game skips any that isn't its last one's next.
	unsigned char changed[MAX_CONFIGDATACACHE]; // The client number each message is about.
	char shownName[SHOWN_NAME_BYTES]; // Sent instead of shownNum's own name, unless it's empty.
	int shownNum;
	int shownAt;
} clientNames_t;

static inline void ClientNames_Add(clientNames_t *names, int clientNum)
{
	++names->sequence;
	names->changed[names->sequence % MAX_CONFIGDATACACHE] = (unsigned char)clientNum;
}

// A player's own name or clan tag changed, or the slot has another player.
static inline void ClientNames_OnChanged(clientNames_t *names, int clientNum)
{
	if (names->shownNum == clientNum)
	{
		names->shownName[0] = '\0';
	}
	ClientNames_Add(names, clientNum);
}

// A gamestate has every player's own name.
static inline void ClientNames_OnGamestate(clientNames_t *names)
{
	names->shownName[0] = '\0';
}

static inline const char *ClientNames_NameOf(const clientNames_t *names, int clientNum, const char *ownName)
{
	return names->shownName[0] && names->shownNum == clientNum ? names->shownName : ownName;
}

// Hot, once a snapshot. Sends the client name for clientNum instead of ownName,
// and the last such player's own name again. A clientNum of -1 is nobody.
static inline void ClientNames_Show(clientNames_t *names, int acknowledged, int clientNum, const char *name, const char *ownName, int now)
{
	int isShown = names->shownName[0] != '\0';
	int isWanted = clientNum >= 0 && name[0] && strcmp(name, ownName);

	if (isWanted && isShown && names->shownNum == clientNum && !strcmp(name, names->shownName))
	{
		names->shownAt = now;
		return;
	}
	if (!isWanted && (!isShown || (clientNum != names->shownNum && (unsigned int)(now - names->shownAt) < SHOWN_NAME_HOLD_MSEC)))
	{
		return;
	}
	if (names->sequence - acknowledged >= MAX_UNACKED_SHOWN_NAMES)
	{
		return;
	}
	if (isShown && !(isWanted && names->shownNum == clientNum))
	{
		names->shownName[0] = '\0';
		ClientNames_Add(names, names->shownNum);
	}
	if (isWanted)
	{
		strncpy(names->shownName, name, sizeof(names->shownName) - 1);
		names->shownName[sizeof(names->shownName) - 1] = '\0';
		names->shownNum = clientNum;
		names->shownAt = now;
		ClientNames_Add(names, clientNum);
	}
}

#endif
