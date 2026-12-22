/*
 * This file is part of the MAVLink Router project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#pragma once

/*
 * POSIX asynchronous I/O is only used to fsync log files. Older C libraries, such as Android's before API level 28,
 * have no <aio.h>: there the fsync is done at once instead, which is what the rest of the code expects to have
 * happened by the next call.
 */
#if __has_include(<aio.h>) && (!defined(__ANDROID__) || __ANDROID_API__ >= 28)
#include <aio.h>
#else
#include <errno.h>
#include <signal.h>
#include <unistd.h>

struct aiocb {
    int aio_fildes;
    struct sigevent aio_sigevent;
};

static inline int aio_error(const struct aiocb *)
{
    return 0;
}

static inline int aio_fsync(int, struct aiocb *cb)
{
    return fdatasync(cb->aio_fildes);
}
#endif
