#include "menubar.h"

#include "base/apppaths.h"

#include "qlogger/qloggerfactory.h"
#include "qwlanmanager/qwlantypes.h"
#include "toolboxqt/widgets/dialogabout.h"

#include <QDesktopServices>
#include <QDir>
#include <QLibraryInfo>
#include <QMessageBox>
#include <QUrl>

MenuBar::MenuBar(QWidget *parent)
    : QMenuBar(parent)
{
    initMenus();
}

void MenuBar::initMenus()
{
    initMenuOpen();
    initMenuHelp();
}

void MenuBar::initMenuOpen()
{
    /* Create "open" menu */
    QMenu *menu = new QMenu(tr("Open"), this);

    /* Create all "open" actions */
    QAction *openDirDataUser = menu->addAction(tr("User data directory"));
    QAction *openDirDataShared = menu->addAction(tr("Shared data directory"));
    QAction *openDirLogs = menu->addAction(tr("Logs directory"));

    /* Associate actions to slots */
    QObject::connect(openDirDataUser, &QAction::triggered, this, [this](){
        openDirectory(AppPaths::dirDataUser());
    });
    QObject::connect(openDirDataShared, &QAction::triggered, this, [this](){
        openDirectory(AppPaths::dirDataSharedWritable());
    });
    QObject::connect(openDirLogs, &QAction::triggered, this, [this](){
        openDirectory(AppPaths::dirLogs());
    });

    /* Add menu to bar */
    addMenu(menu);
}

void MenuBar::initMenuHelp()
{
    /* Create "about" menu */
    QMenu *menu = new QMenu(tr("Help"), this);

    /* Create all "about" actions */
    QAction *aboutApp = menu->addAction(tr("About"));
    QAction *aboutQt = menu->addAction(tr("About Qt"));

    /* Associate actions to slots */
    QObject::connect(aboutApp, &QAction::triggered, this, &MenuBar::showHelpAbout);
    QObject::connect(aboutQt, &QAction::triggered, this, &MenuBar::showHelpAboutQt);

    /* Add menu to bar */
    addMenu(menu);
}

/*!
 * \brief Open directory with system file explorer
 * \details
 * An error popup is displayed if directory doesn't exist or can't be opened.
 *
 * \param[in] dirPath
 * Absolute path of directory to open.
 */
void MenuBar::openDirectory(const QString &dirPath)
{
    /* Verify directory existence */
    if(!QDir(dirPath).exists()){
        qWarning("Unable to open directory, path doesn't exist [path: %s]", qUtf8Printable(dirPath));
        QMessageBox::warning(this, tr("Open directory"), tr("This path doesn't exist:\n%1").arg(QDir::toNativeSeparators(dirPath)));
        return;
    }

    /* Open directory */
    if(!QDesktopServices::openUrl(QUrl::fromLocalFile(dirPath))){
        qWarning("Unable to open directory [path: %s]", qUtf8Printable(dirPath));
        QMessageBox::warning(this, tr("Open directory"), tr("Unable to open directory:\n%1").arg(QDir::toNativeSeparators(dirPath)));
    }
}

void MenuBar::showHelpAbout()
{
    /* Create dialog about */
    tbq::DialogAbout *dialogAbout = new tbq::DialogAbout(this);
    dialogAbout->setAttribute(Qt::WA_DeleteOnClose);

    /* Set informations */
    // Set app main informations
    dialogAbout->addSectionAbout(tr("This application is used to manage networks"),
        tbq::RichLink(QUrl("https://github.com/legerch/QWlanManagerApp")),
        tbq::RichLink(QUrl("https://github.com/legerch/QWlanManagerApp/issues"))
    );

    // Set dependency section
    const tbq::DialogAbout::ListDeps listDeps = {
        tbq::DepInfos(tbq::RichLink(QUrl("https://www.qt.io/"), "Qt Framework"), QLibraryInfo::version()),

        tbq::DepInfos(tbq::RichLink(QUrl("https://github.com/legerch/QLogger"), "QLogger"), QLogger::QLoggerFactory::getLibraryVersion()),
        tbq::DepInfos(tbq::RichLink(QUrl("https://github.com/legerch/QWlanManager"), "QWlanManager"), qwm::getLibraryVersion()),
        tbq::DepInfos(tbq::RichLink(QUrl("https://github.com/legerch/ToolBoxQt"), "Toolbox Qt"), QVersionNumber::fromString(TOOLBOXQT_VERSION_STR))
    };
    dialogAbout->addSectionDeps(listDeps);

    // Set credit section
    const tbq::DialogAbout::ListResGroups listRes = {
        {
            .name = tr("Icons"),
            .listRes = {
                {.source = tbq::RichLink(QUrl("https://www.flaticon.com/free-icon/wifi-router_2876860"), tr("Main logo")), .author = "Freepik", .license = "Flaticon License"},
                {.source = tbq::RichLink(QUrl("https://www.flaticon.com/free-icon/reload_560463"), tr("Refresh")), .author = "Freepik", .license = "Flaticon License"},
                {.source = tbq::RichLink(QUrl("https://www.flaticon.com/free-icon/compose_10747217"), tr("Edit")), .author = "Arkinasi", .license = "Flaticon License"},
            }
        }
    };
    dialogAbout->addSectionRessources(listRes);

    // Add useful documents
    dialogAbout->addSectionChangelog(QUrl("qrc:/docs/changelog"));
    dialogAbout->addSectionLicense(QUrl("qrc:/docs/license"));

    /* Display dialog about */
    dialogAbout->show();
}

void MenuBar::showHelpAboutQt()
{
    QMessageBox::aboutQt(this);
}
