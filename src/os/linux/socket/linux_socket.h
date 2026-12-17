#ifndef LINUX_SOCKET_H
#define LINUX_SOCKET_H

#include <sys/socket.h>
#include <sys/epoll.h>
#include <netinet/in.h>


typedef struct LINUX_SOCK_Connection LINUX_SOCK_Connection;
struct LINUX_SOCK_Connection
{
	LINUX_SOCK_Connection *next;
	LINUX_SOCK_Connection *prev;
	SOCK_Endpoint endpoint;
	SOCK_Protocol protocol;

	S32 socket;
};

typedef struct LINUX_SOCK_ConnectionSlot LINUX_SOCK_ConnectionSlot;
struct LINUX_SOCK_ConnectionSlot
{
	LINUX_SOCK_Connection *first;
	LINUX_SOCK_Connection *last;
};

typedef struct LINUX_SOCK_Session LINUX_SOCK_Session;
struct LINUX_SOCK_Session
{
	LINUX_SOCK_Session *next;
	LINUX_SOCK_Session *prev;
	Arena *arena;
	GuardedRing *u2s_ring; // user2sock_ring
	GuardedRing *s2u_ring; // sock2user_ring
	S32 epoll_fd;
	SOCK_WakeupFunctionType *wakeup_hook;
	S32 tcp_listen_socket;
	U64 connection_slots_count;
	StripeArray connection_stripes;
	LINUX_SOCK_ConnectionSlot *connection_slots;
	Thread listener_thread;
};


typedef struct LINUX_SOCK_State LINUX_SOCK_State;
struct LINUX_SOCK_State
{
	Arena *arena;
	RWMutex session_rw_mutex;
	LINUX_SOCK_Session *first_session;
	LINUX_SOCK_Session *last_session;
};

global LINUX_SOCK_State *linux_sock_state = 0;

internal void linux_sock_listener_thread_entry_point(void *p);


// Helpers
internal SOCK_Endpoint sock_endpoint_from_sockaddr(struct sockaddr *addr);


#endif // LINUX_SOCKET_H
