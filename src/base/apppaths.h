#ifndef APPPATHS_H
#define APPPATHS_H

#include <QString>

/*!
 * \brief Centralize all paths used by application
 * \details
 * Application files paths (logs, settings, etc...) are built from application writable data folder, which depends on OS
 * (managed by Qt via \c QStandardPaths), for example:
 * - Windows: <tt>%LOCALAPPDATA%/<company-id>/<app-id></tt>
 * - MacOS: <tt>~/Library/Application Support/<company-id>/<app-id></tt>
 * - Linux: <tt>~/.local/share/<company-id>/<app-id></tt>
 *
 * \note
 * All methods are thread-safe.
 *
 * \warning
 * Organization and application names must be set before calling any method
 * (via \c QCoreApplication::setOrganizationName() and \c QCoreApplication::setApplicationName()),
 * paths would be wrong otherwise.
 */
namespace AppPaths
{
    QString dirAppData();

    QString dirLogs();
    QString fileLog();

    QString dirTranslationsApp();
    QString dirTranslationsQt();
}

#endif // APPPATHS_H
