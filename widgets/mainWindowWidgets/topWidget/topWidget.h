#pragma once

#include <QWidget>

#include "widgets/mainWindow.h"

#include "widgets/mainWindowWidgets/middleWidget/right/middleRightWidget.h"

class topWidget : public QWidget {
  public:
    topWidget(middleRightWidget* middleRightWidgetPointer);
};