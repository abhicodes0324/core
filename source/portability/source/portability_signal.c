/*
 *	Portability Library by Parra Studios
 *	A generic cross-platform portability utility.
 *
 *	Copyright (C) 2016 - 2026 Vicente Eduardo Ferrer Garcia <vic798@gmail.com>
 *
 *	Licensed under the Apache License, Version 2.0 (the "License");
 *	you may not use this file except in compliance with the License.
 *	You may obtain a copy of the License at
 *
 *		http://www.apache.org/licenses/LICENSE-2.0
 *
 *	Unless required by applicable law or agreed to in writing, software
 *	distributed under the License is distributed on an "AS IS" BASIS,
 *	WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *	See the License for the specific language governing permissions and
 *	limitations under the License.
 *
 */

/* -- Headers -- */

#include <portability/portability_signal.h>

#include <stdlib.h>

#if defined(__unix__) || defined(__APPLE__) || (defined(__APPLE__) && defined(__MACH__))
	#include <signal.h>
	#include <unistd.h>
#elif defined(_WIN32)
	#include <windows.h>
#endif

/* -- Member Data -- */

struct portability_signal_node_type
{
	portability_signal_fn handler;
	struct portability_signal_node_type *next;
};

/* -- Private Variables -- */

static struct portability_signal_node_type *signal_list = NULL;
static int signal_initialized = 0;

/* -- Private Methods -- */

static void portability_signal_execute(int signum)
{
	if (signal_list != NULL)
	{
		struct portability_signal_node_type *iterator = signal_list;

		while (iterator != NULL)
		{
			if (iterator->handler != NULL)
			{
				iterator->handler(signum);
			}

			iterator = iterator->next;
		}
	}
}

#if defined(__unix__) || defined(__APPLE__) || (defined(__APPLE__) && defined(__MACH__))
static void portability_signal_handler(int signum)
{
	portability_signal_execute(signum);
	
	/* Restore default signal handler and re-raise it to exit */
	signal(signum, SIG_DFL);
	raise(signum);
}
#elif defined(_WIN32)
static BOOL WINAPI portability_signal_handler(DWORD signal)
{
	if (signal == CTRL_C_EVENT || signal == CTRL_BREAK_EVENT)
	{
		portability_signal_execute((int)signal);
		
		/* Return FALSE to pass the signal to the next handler (default behavior which halts program) */
		return FALSE;
	}

	return FALSE;
}
#endif

/* -- Methods -- */

int portability_signal_initialize(void)
{
	if (signal_list == NULL)
	{
		signal_list = malloc(sizeof(struct portability_signal_node_type));

		if (signal_list == NULL)
		{
			return 1;
		}

		signal_list->handler = NULL;
		signal_list->next = NULL;
	}

	if (signal_initialized == 0)
	{
#if defined(__unix__) || defined(__APPLE__) || (defined(__APPLE__) && defined(__MACH__))
		struct sigaction sa;
		sa.sa_handler = portability_signal_handler;
		sigemptyset(&sa.sa_mask);
		sa.sa_flags = 0;

		if (sigaction(SIGINT, &sa, NULL) == -1)
		{
			return 1;
		}
		if (sigaction(SIGTERM, &sa, NULL) == -1)
		{
			return 1;
		}
#elif defined(_WIN32)
		if (!SetConsoleCtrlHandler(portability_signal_handler, TRUE))
		{
			return 1;
		}
#else
		/* Not supported */
#endif
		signal_initialized = 1;
	}

	return 0;
}

int portability_signal_register(portability_signal_fn handler)
{
	if (signal_list == NULL)
	{
		return 1;
	}

	if (signal_list->handler == NULL)
	{
		signal_list->handler = handler;
	}
	else
	{
		struct portability_signal_node_type *iterator = signal_list;

		/* Find the last or duplicates */
		for (;;)
		{
			if (iterator->handler == handler)
			{
				/* Already registered, skip */
				return 1;
			}

			if (iterator->next == NULL)
			{
				break;
			}

			iterator = iterator->next;
		}

		/* Allocate the new node */
		struct portability_signal_node_type *node = malloc(sizeof(struct portability_signal_node_type));

		if (node == NULL)
		{
			return 1;
		}

		node->handler = handler;
		node->next = signal_list;

		/* Insert it at the begining */
		signal_list = node;
	}

	return 0;
}
