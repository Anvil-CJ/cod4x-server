#ifndef NET_QPORT_H
#define NET_QPORT_H

// ANVIL: added. Netchan_Init registers net_qport from 1 up, and a default
// outside its range is a fatal error, so 1 start in 65,536 died on a random
// port of 0. Kept free of engine headers so tests can include it.

static inline int NetQport_FromRandom(int random)
{
	int port = random & 0xffff;

	return port ? port : 1;
}

#endif
