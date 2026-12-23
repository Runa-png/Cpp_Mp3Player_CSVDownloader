#pragma once

#include <QWidget>
#include <QStackedWidget>

#include "widgets/mainWindowWidgets/bottomWidget/bottomWidget.h"
#include "widgets/mainWindowWidgets/topWidget/topWidget.h"
#include "widgets/mainWindowWidgets/middleWidget/left/middleLeftWidget.h"
#include "widgets/mainWindowWidgets/middleWidget/right/middleRightWidget.h"

class mainWindow : public QWidget {
  public:
    middleRightWidget* middleRightWindowWidget;  
    mainWindow();
    middleLeftWidget* middleLeftWindowWidget;
};