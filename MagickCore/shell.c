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

  MagickCore methods for the user's commands: libMagickShell.
*/
#include "MagickCore/studio.h"
#include "MagickCore/shell-private.h"
#include "MagickCore/utility-private.h"

MagickExport FILE *MagickShellOpen(const char *command,const char *type)
{
  return(popen_utf8(command,type));
}

MagickExport int MagickShellRun(const char *command)
{
  return(system(command));
}
