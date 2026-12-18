#ifndef SHAPESLIB_GLOBAL_H
#define SHAPESLIB_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(SHAPESLIB_LIBRARY)
#  define SHAPESLIB_EXPORT Q_DECL_EXPORT
#else
#  define SHAPESLIB_EXPORT Q_DECL_IMPORT
#endif

#endif // SHAPESLIB_GLOBAL_H
