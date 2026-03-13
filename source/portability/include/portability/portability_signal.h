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

#ifndef PORTABILITY_SIGNAL_H
#define PORTABILITY_SIGNAL_H 1

/* -- Headers -- */

#include <portability/portability_api.h>

#ifdef __cplusplus
extern "C" {
#endif

/* -- Type Definitions -- */

typedef void (*portability_signal_fn)(int);

/* -- Methods -- */

/**
*  @brief
*    Initialize signal listener instance for custom signal handlers
*
*  @return
*    Zero if success, different from zero otherwise
*/
PORTABILITY_API int portability_signal_initialize(void);

/**
*  @brief
*    Register handler to be run on receive termination signals
*
*  @param[in] handler
*    Function pointer to the handler that will be executed
*
*  @return
*    Zero if success, different from zero otherwise
*/
PORTABILITY_API int portability_signal_register(portability_signal_fn handler);

#ifdef __cplusplus
}
#endif

#endif /* PORTABILITY_SIGNAL_H */
