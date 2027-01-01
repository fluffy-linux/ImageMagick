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

  MagickCore private methods for libraries that are opened when they are
  needed.
*/
#ifndef MAGICKCORE_LATE_PRIVATE_H
#define MAGICKCORE_LATE_PRIVATE_H

#include "MagickCore/magick-type.h"

#if defined(__cplusplus) || defined(c_plusplus)
extern "C" {
#endif

/*
  A library that few images need is opened for the first one that does, so it
  needn't be installed.  With

    #define BzlibFunctions(Late)  Late(BZ2_bzopen) Late(BZ2_bzread)
    LateLibrary(bzlib,"libbz2.so.1.0",BzlibFunctions)

  OpenLateLibrary(bzlib) is MagickFalse without it, and after that
  bzlib.BZ2_bzopen() is its function.
*/
#define LateField(function)  __typeof__(&function) function;
#define LateName(function)  #function,
#define LateLibrary(library,soname,functions) \
  static const char *const library ## _soname = soname; \
  static const char *const library ## _names[] = { functions(LateName) }; \
  static struct { functions(LateField) } library;
#define OpenLateLibrary(library)  OpenLateFunctions(library ## _soname, \
  library ## _names,sizeof(library ## _names)/sizeof(*library ## _names), \
  (void **) &library)

/*
  An ELF note names the library, for what reads which libraries a program uses:
  https://uapi-group.org/specifications/specs/elf_dlopen_metadata/
*/
#define LateNote(library,soname,description) \
  LateNoteText(library,"[{\"feature\":\"" #library "\",\"description\":\"" \
    description "\",\"priority\":\"suggested\",\"soname\":[\"" soname "\"]}]")
#define LateNoteText(library,text) \
  __attribute__((used,section(".note.dlopen"),aligned(4))) static const struct \
  { \
    unsigned int \
      name_size, \
      size, \
      type; \
\
    char \
      name[4], \
      note[(sizeof(text)+3)/4*4]; \
  } library ## _note = { 4, sizeof(text), 0x407c0c0a, "FDO", text };

/*
  ImageMagick's own ones: libMagickX11-7.Q16HDRI.so.
*/
#define MagickLateLibrary(name)  "libMagick" name MAGICKCORE_LATE_SUFFIX

extern MagickExport MagickBooleanType
  OpenLateFunctions(const char *,const char *const *,const size_t,void **);

#if defined(__cplusplus) || defined(c_plusplus)
}
#endif

#endif
