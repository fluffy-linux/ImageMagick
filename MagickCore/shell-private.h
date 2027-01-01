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

  MagickCore private methods for the user's commands.
*/
#ifndef MAGICKCORE_SHELL_PRIVATE_H
#define MAGICKCORE_SHELL_PRIVATE_H

#include <stdio.h>

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

/*
  popen() and system(), which run a shell, are called in a library of their own,
  libMagickShell, which is opened for the first command that wants one, so
  needn't be installed.
*/
extern MagickExport FILE
  *MagickShellOpen(const char *,const char *);

extern MagickExport int
  MagickShellRun(const char *);

#define ShellFunctions(Late)  Late(MagickShellOpen) Late(MagickShellRun)

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
