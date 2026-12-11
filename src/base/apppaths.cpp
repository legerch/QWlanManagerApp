#include "apppaths.h"

#include "base/qwlanapp_global.h"

#include <QCoreApplication>
#include <QDir>
#include <QLibraryInfo>
#include <QStandardPaths>

/*****************************/
/* Private methods           */
/*****************************/

/*!
 * \brief Get relative path identifying application
 * \details
 * Use same format as \c QStandardPaths: <tt><company-id>/<app-id></tt>
 * (company part is omitted if not set).
 *
 * \return
 * Returns relative path identifying application.
 */
static QString pathAppId()
{
    const QString org = QCoreApplication::organizationName();
    const QString app = QCoreApplication::applicationName();

    if(org.isEmpty()){
        return app;
    }

    return org + '/' + app;
}

/*****************************/
/* Public methods            */
/*****************************/

/*!
 * \brief Get user data folder
 * \details
 * Folder specific to each user, always writable by application. \n
 * Base folder of all user files (logs, settings, etc...).
 *
 * \warning
 * Folder may not exist, callers must handle it.
 *
 * \return
 * Returns absolute path of user data folder.
 */
QString AppPaths::dirDataUser()
{
    return QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
}

/*!
 * \brief Get shared writable data folder
 * \details
 * Folder shared between all users of the machine, used for data
 * that all users must be able to modify (common database, licence, etc...).
 *
 * \warning
 * Operating systems don't allow users to write into this folder by default:
 * application installer must create it and set its write permissions for all users. \n
 * Folder may not exist, callers must handle it.
 *
 * \return
 * Returns absolute path of shared writable data folder.
 */
QString AppPaths::dirDataSharedWritable()
{
#if defined(Q_OS_WIN)
    const QString dirRoot = QDir::fromNativeSeparators(qEnvironmentVariable("ProgramData", "C:/ProgramData"));
#elif defined(Q_OS_MACOS)
    const QString dirRoot = "/Library/Application Support";
#elif defined(QWLANAPP_OS_LINUX_ONLY)
    const QString dirRoot = "/var/lib";
#else
#   error "OS not supported"
#endif

    return QDir(dirRoot).filePath(pathAppId());
}

/*!
 * \brief Get shared read-only data folder
 * \details
 * Folder installed with application, shared between all users and never
 * modified by application (default configuration, static data, etc...).
 *
 * \warning
 * Built from application executable location, an instance of
 * \c QCoreApplication must exist before calling this method. \n
 * Folder may not exist, callers must handle it.
 *
 * \return
 * Returns absolute path of shared read-only data folder.
 */
QString AppPaths::dirDataSharedReadOnly()
{
    const QDir dirApp(QCoreApplication::applicationDirPath());

#if defined(Q_OS_WIN)
    return dirApp.filePath("data");
#elif defined(Q_OS_MACOS)
    return QDir::cleanPath(dirApp.filePath("../Resources"));
#elif defined(QWLANAPP_OS_LINUX_ONLY)
    return QDir::cleanPath(dirApp.filePath("../share/" + pathAppId()));
#else
#   error "OS not supported"
#endif
}

/*!
 * \brief Get folder containing application log files
 *
 * \return
 * Returns absolute path of logs folder.
 */
QString AppPaths::dirLogs()
{
    return QDir(dirDataUser()).filePath("logs");
}

/*!
 * \brief Get main log file of application
 *
 * \return
 * Returns absolute path of main log file.
 */
QString AppPaths::fileLog()
{
    return QDir(dirLogs()).filePath("log.txt");
}

/*!
 * \brief Get folder containing application translation files
 *
 * \return
 * Returns ressources path of application translations folder.
 */
QString AppPaths::dirTranslationsApp()
{
    return QWLANAPP_TRANSLATIONS_PATH;   // Set by CMake
}

/*!
 * \brief Get folder containing Qt translation files
 * \details
 * Used for Qt standard dialogs and widgets ("Cancel", "Yes", etc...).
 *
 * \return
 * Returns absolute path of Qt translations folder.
 */
QString AppPaths::dirTranslationsQt()
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return QLibraryInfo::path(QLibraryInfo::TranslationsPath);
#else
    return QLibraryInfo::location(QLibraryInfo::TranslationsPath);
#endif
}
