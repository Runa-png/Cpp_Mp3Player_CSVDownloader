#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include "colors/colors.h"
#include "widgets/mainWindowWidgets/middleWidget/right/middleRightWidget.h"

middleRightWidget::middleRightWidget() : QWidget() {
  QVBoxLayout* topLayout = new QVBoxLayout(this);
  topLayout->setContentsMargins(0,0,0,0);

  QWidget* mainWidget = new QWidget();
  mainWidget->setStyleSheet(QString::fromStdString(
    std::format(R"(
      background-color: {};
    )", colors::color3
  )
  ));
  QVBoxLayout* mainLayout = new QVBoxLayout(mainWidget);
  mainLayout->setContentsMargins(0,0,0,0);

  // Stacked Widget
  stackedWidget = new QStackedWidget();
  mainLayout->addWidget(stackedWidget, 1);

  // Add widgets to the stacked widget
  downloadWidget* downloadStackedWidget = new downloadWidget();
  musicManagement* musicManagementStackedWidget = new musicManagement();
  createPlaylistStackedWidget = new createPlaylist();
  
  stackedWidget->addWidget(downloadStackedWidget); // Index 0
  stackedWidget->addWidget(musicManagementStackedWidget); // Index 1
  stackedWidget->addWidget(createPlaylistStackedWidget); // Index 2
  
  stackedWidget->setCurrentIndex(2);

  topLayout->addWidget(mainWidget); 
}