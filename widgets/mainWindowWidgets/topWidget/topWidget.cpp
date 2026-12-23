#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include <QToolBar>
#include <QToolButton>
#include <QMenu>

#include "colors/colors.h"
#include "widgets/mainWindowWidgets/topWidget/topWidget.h"

topWidget::topWidget(middleRightWidget* middleRightWidgetPointer) : QWidget() {
  QVBoxLayout* topLayout = new QVBoxLayout(this);
  topLayout->setContentsMargins(0,0,0,0);

  QWidget* mainWidget = new QWidget();
  mainWidget->setStyleSheet(QString::fromStdString(
    std::format(R"(
      background-color: {};
    )", colors::color1
  )
  ));

  QVBoxLayout* mainLayout = new QVBoxLayout(mainWidget);
  mainLayout->setContentsMargins(0,0,0,0);

  // Main toolbar
  QToolBar* toolbar = new QToolBar("main toolbar");

  // Music Options
  QToolButton* musicToolButton = new QToolButton();
  musicToolButton->setStyleSheet(QString::fromStdString(std::format(R"(font-size:17px; font-weight: 500;)")));
  musicToolButton->setText("Music");
  musicToolButton->setPopupMode(QToolButton::InstantPopup);
  
  QMenu* musicMenu = new QMenu(musicToolButton);
  musicMenu->setStyleSheet(QString::fromStdString(std::format(R"(QMenu {{background-color:{};}} QMenu::item {{color:{};}} QMenu::item:selected {{color: {}}})", colors::color5, colors::text1, colors::color1)));
  QAction* downloadMusicSelected = musicMenu->addAction("Download Music");
  QAction* manageMusicSelected = musicMenu->addAction("Manage Music");

  connect(downloadMusicSelected, &QAction::triggered, this, [this, middleRightWidgetPointer]() {middleRightWidgetPointer->stackedWidget->setCurrentIndex(0);}); // Download Music
  connect(manageMusicSelected, &QAction::triggered, this, [this, middleRightWidgetPointer]() {middleRightWidgetPointer->stackedWidget->setCurrentIndex(1);}); // Manage Music

  musicToolButton->setMenu(musicMenu);

  // Playlist Options
  QToolButton* playlistToolButton = new QToolButton();
  playlistToolButton->setStyleSheet(QString::fromStdString(std::format(R"(font-size:17px; font-weight: 500;)")));
  playlistToolButton->setText("Playlist");
  playlistToolButton->setPopupMode(QToolButton::InstantPopup);
  
  QMenu* playlistMenu = new QMenu(playlistToolButton);
  playlistMenu->setStyleSheet(QString::fromStdString(std::format(R"(QMenu {{background-color:{};}} QMenu::item {{color:{};}} QMenu::item:selected {{color: {}}})", colors::color5, colors::text1, colors::color1)));
  QAction* createPlaylistSelected = playlistMenu->addAction("Create Playlist");
  connect(createPlaylistSelected, &QAction::triggered, this, [this, middleRightWidgetPointer]() {middleRightWidgetPointer->stackedWidget->setCurrentIndex(2);}); // Create playlist


  playlistToolButton->setMenu(playlistMenu);

  // Add Widgets
  toolbar->addWidget(musicToolButton);
  toolbar->addWidget(playlistToolButton);

  mainLayout->addWidget(toolbar);
  topLayout->addWidget(mainWidget);
}