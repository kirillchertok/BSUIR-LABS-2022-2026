#ifndef STRLIB_GLOBAL_H
#define STRLIB_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(STRLIB_LIBRARY)
#  define STRLIB_EXPORT Q_DECL_EXPORT
#else
#  define STRLIB_EXPORT Q_DECL_IMPORT
#endif

#endif // STRLIB_GLOBAL_H
