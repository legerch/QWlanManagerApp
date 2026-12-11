#ifndef APPPATHS_H
#define APPPATHS_H

/*!
 * \file apppaths.h
 *
 * \note
 * Based on <a href="https://github.com/legerch/projects-template">Projects template repository</a>.
 * Template file version: 2026-12-11
 */

#include <QString>

/*!
 * \brief Centralize all paths used by application
 * \details
 * Application data are split into three categories:
 * - User data (dirDataUser()): specific to each user, always writable (logs, settings, etc...)
 * - Shared writable data (dirDataSharedWritable()): shared between all users of the machine (common database, licence, etc...),
 * folder and its write permissions must be set by application installer
 * - Shared read-only data (dirDataSharedReadOnly()): installed with application, shared between all users and never modified
 *
 * Paths depend on OS:
 * | Category         | Windows                                       | MacOS                                                        | Linux                                         |
 * |------------------|-----------------------------------------------|--------------------------------------------------------------|-----------------------------------------------|
 * | User             | <tt>%LOCALAPPDATA%/<company-id>/<app-id></tt> | <tt>~/Library/Application Support/<company-id>/<app-id></tt> | <tt>~/.local/share/<company-id>/<app-id></tt> |
 * | Shared writable  | <tt>%ProgramData%/<company-id>/<app-id></tt>  | <tt>/Library/Application Support/<company-id>/<app-id></tt>  | <tt>/var/lib/<company-id>/<app-id></tt>       |
 * | Shared read-only | <tt><app-dir>/data</tt>                       | <tt><bundle>/Contents/Resources</tt>                         | <tt><prefix>/share/<company-id>/<app-id></tt> |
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
    QString dirDataUser();
    QString dirDataSharedWritable();
    QString dirDataSharedReadOnly();

    QString dirLogs();
    QString fileLog();

    QString dirTranslationsApp();
    QString dirTranslationsQt();
}

#endif // APPPATHS_H
