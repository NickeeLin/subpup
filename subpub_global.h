#ifndef SUBPUB_GLOBAL_H
#define SUBPUB_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(SUBPUB_LIBRARY)
#  define SUBPUB_EXPORT Q_DECL_EXPORT
#else
#  define SUBPUB_EXPORT Q_DECL_IMPORT
#endif

#endif // SUBPUB_GLOBAL_H
