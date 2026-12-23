#pragma once

#include <QWidget>
#include <QStackedWidget>

#include "widgets/stackedWidgets/downloadWidget/downloadWidget.h"
#include "widgets/stackedWidgets/musicManagementWidget/musicManagement.h"
#include "widgets/stackedWidgets/playlistManagement/create/createPlaylist.h"

class middleRightWidget : public QWidget {
  public:
    middleRightWidget();
    QStackedWidget* stackedWidget;

    // downloadWidget* downloadStackedWidget = new downloadWidget();
    // musicManagement* musicManagementStackedWidget = new musicManagement();
    createPlaylist* createPlaylistStackedWidget;
};