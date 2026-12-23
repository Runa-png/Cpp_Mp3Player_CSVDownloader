#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include "colors/colors.h"
#include "widgets/mainWindowWidgets/bottomWidget/bottomWidget.h"

bottomWidget::bottomWidget() : QWidget() {
  QVBoxLayout* topLayout = new QVBoxLayout(this);
  topLayout->setContentsMargins(0,0,0,0);

  QWidget* mainWidget = new QWidget();
  mainWidget->setStyleSheet(QString::fromStdString(
    std::format(R"(
      background-color: {};
    )", colors::color3
  )
  ));

  topLayout->addWidget(mainWidget);
}