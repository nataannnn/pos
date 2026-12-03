#ifndef BIGNUMBER_GLOBAL_H
#define BIGNUMBER_GLOBAL_H

#include <QtCore/qglobal.h>

// Beim Bauen der DLL ist BIGNUMBER_LIBRARY definiert (siehe .pro) -> exportieren.
// Im Projekt PA1 ist es NICHT definiert -> importieren.
#if defined(BIGNUMBER_LIBRARY)
#  define BIGNUMBER_EXPORT Q_DECL_EXPORT
#else
#  define BIGNUMBER_EXPORT Q_DECL_IMPORT
#endif

#endif // BIGNUMBER_GLOBAL_H
