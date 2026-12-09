#include "apppaths.h"

#include <QDir>
#include <QLibraryInfo>
#include <QStandardPaths>

/*!
 * \brief Get application writable data folder
 * \details
 * Base folder of all application files.
 *
 * \return
 * Returns absolute path of application data folder.
 */
QString AppPaths::dirAppData()
{
    return QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
}

/*!
 * \brief Get folder containing application log files
 *
 * \return
 * Returns absolute path of logs folder.
 */
QString AppPaths::dirLogs()
{
    return QDir(dirAppData()).filePath("logs");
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
