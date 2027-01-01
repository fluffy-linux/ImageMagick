/*
  Copyright @ 1999 ImageMagick Studio LLC, a non-profit organization
  dedicated to making software imaging solutions freely available.

  You may not use this file except in compliance with the License.  You may
  obtain a copy of the License at

    https://imagemagick.org/license/

  Unless required by applicable law or agreed to in writing, software
  distributed under the License is distributed on an "AS IS" BASIS,
  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  See the License for the specific language governing permissions and
  limitations under the License.

  MagickCore methods for libraries that are opened when they are needed.
*/

/*
  Include declarations.
*/
#include "MagickCore/studio.h"
#include "MagickCore/late-private.h"
#include "MagickCore/semaphore.h"
#include <dlfcn.h>

/*
  Static declarations.
*/
static SemaphoreInfo
  *late_semaphore = (SemaphoreInfo *) NULL;

/*
  OpenLateFunctions() opens a library and gets its functions, by their names;
  MagickFalse if the library, or one of them, isn't there.  The library is never
  closed.
*/
MagickExport MagickBooleanType OpenLateFunctions(const char *soname,
  const char *const *names,const size_t number_functions,void **functions)
{
  size_t
    i;

  void
    *library;

  if (late_semaphore == (SemaphoreInfo *) NULL)
    ActivateSemaphoreInfo(&late_semaphore);
  LockSemaphoreInfo(late_semaphore);
  if (functions[number_functions-1] == (void *) NULL)
    {
      library=dlopen(soname,RTLD_NOW | RTLD_LOCAL);
      for (i=0; (library != (void *) NULL) && (i < number_functions); i++)
      {
        functions[i]=dlsym(library,names[i]);
        if (functions[i] == (void *) NULL)
          library=(void *) NULL;
      }
    }
  UnlockSemaphoreInfo(late_semaphore);
  return(functions[number_functions-1] != (void *) NULL ? MagickTrue :
    MagickFalse);
}
