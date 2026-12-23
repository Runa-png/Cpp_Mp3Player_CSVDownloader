#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>

// Toolbar
#include <QToolBar>
#include <QToolButton>
#include <QMenu>

#include "widgets/mainWindow.h"

#include "colors/colors.h"

mainWindow::mainWindow() : QWidget() {
  QVBoxLayout* topLayout = new QVBoxLayout(this);
  topLayout->setContentsMargins(0,0,0,0);
  topLayout->setSpacing(0);

  // Middle Section
  QWidget* middleWidget = new QWidget();
  QHBoxLayout* middleLayout = new QHBoxLayout(middleWidget);
  middleLayout->setSpacing(0);
  middleLayout->setContentsMargins(0,0,0,0);
  
  middleLeftWindowWidget = new middleLeftWidget();
  middleLayout->addWidget(middleLeftWindowWidget);
  
  middleRightWindowWidget = new middleRightWidget();
  connect(middleRightWindowWidget->createPlaylistStackedWidget, &createPlaylist::PLAYLISTCREATED, this, [this](){ middleLeftWindowWidget->reload(); });
  middleLayout->addWidget(middleRightWindowWidget);
  
  // Bottom Section
  bottomWidget* bottomWindowWidget = new bottomWidget();
  
  // Top section (It relies on the middle section)
  topWidget* topWindowWidget = new topWidget(middleRightWindowWidget);
  
  topLayout->addWidget(topWindowWidget,3);
  topLayout->addWidget(middleWidget,85);
  topLayout->addWidget(bottomWindowWidget, 12);
}
