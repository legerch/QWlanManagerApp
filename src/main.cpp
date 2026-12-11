#include <QApplication>
#include <QDir>
#include <QIcon>
#include <QLocale>
#include <QStyleHints>
#include <QTranslator>

#include "base/qwlanapp_global.h"
#include "base/apppaths.h"
#include "ui/widgets/mainwindow.h"
#include "qlogger/qloggerfactory.h"

/*****************************/
/* Macro definitions         */
/*****************************/
#define APP_LOG_NB_FILES        3
#define APP_LOG_SIZE            (1024 * 1024 * 5)   // Equals 5 megabytes (Mb)
#define APP_LOG_ENABLE_CONSOLE  true

/*****************************/
/* Local methods             */
/*****************************/

/*!
 * \brief Initialize application logs
 * \details
 * Logs are written into application writable data folder (rotating files)
 * and displayed on console.
 */
static void configureLogs()
{
    QLogger::QLoggerFactory::instance().initLoggerRotating(QFileInfo(AppPaths::fileLog()), APP_LOG_NB_FILES, APP_LOG_SIZE, APP_LOG_ENABLE_CONSOLE);
}

/*!
 * \brief Load translation file matching system language and install it into application
 *
 * \param[in] app
 * Application instance, owner of created translator
 * \param[in] fileName
 * Base name of translation file (example: "qt" for "qt_fr.qm")
 * \param[in] dirPath
 * Directory containing translation files
 */
static void installTranslator(QCoreApplication &app, const QString &fileName, const QString &dirPath)
{
    QTranslator *translator = new QTranslator(&app);    // Owned by application: translations stay available as long as application is running
    if(translator->load(QLocale(), fileName, "_", dirPath)){
        app.installTranslator(translator);
    }else{
        delete translator;                              // Language not supported: source strings are used
    }
}

/*!
 * \brief Load translations according to system language
 * \details
 * Source strings are used if language isn't supported.
 *
 * \param[in] app
 * Application instance
 */
static void configureTranslations(QCoreApplication &app)
{
    /* Qt translations: standard dialogs and widgets of all used Qt modules ("Cancel", "Yes", etc...) */
    installTranslator(app, "qt", AppPaths::dirTranslationsQt());

    /* Application translations */
    installTranslator(app, QWLANAPP_INFO_ID, AppPaths::dirTranslationsApp());
}

/*!
 * \brief Configure application theme (icons and color scheme)
 *
 * \param[in] app
 * Application instance
 */
static void configureTheme(QGuiApplication &app)
{
    /* Set ressources theme path */
    QStringList themePathsList = QIcon::themeSearchPaths();
    themePathsList << ":/assets/icons";
    QIcon::setThemeSearchPaths(themePathsList);
    QIcon::setFallbackThemeName(QIcon::themeName());

    /* Force theme to light (since dark is not supported on our app) */
#if QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
    app.styleHints()->setColorScheme(Qt::ColorScheme::Light);
#else
    Q_UNUSED(app);
#endif
    QIcon::setThemeName("light");
}

/*****************************/
/* Main method               */
/*****************************/

int main(int argc, char *argv[])
{
    /* Set basic application properties */
    QCoreApplication::setOrganizationName(QWLANAPP_INFO_COMPANY_ID);
    QCoreApplication::setApplicationName(QWLANAPP_INFO_ID);
    QCoreApplication::setApplicationVersion(QWLANAPP_VERSION_STR);

    /* Initialize logs */
    configureLogs();
    qInfo("Application '%s' is started [version: %s]", QWLANAPP_INFO_NAME, QWLANAPP_VERSION_STR);
    qInfo("Application user data are stored into directory [path: %s]", qUtf8Printable(QDir::toNativeSeparators(AppPaths::dirDataUser())));

    /* Create application */
    QApplication app(argc, argv);

    /* Configure application */
    app.setApplicationDisplayName(QWLANAPP_INFO_NAME);
    app.setWindowIcon(QIcon(":/logo/main"));
    configureTranslations(app);
    configureTheme(app);

    /* Load application */
    MainWindow window;
    window.show();

    /* Start the application */
    const int exitCode = app.exec();
    qInfo("Application '%s' is stopped [exit code: %d]", QWLANAPP_INFO_NAME, exitCode);

    return exitCode;
}
