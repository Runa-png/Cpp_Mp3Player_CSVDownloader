#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>

#include <map>
#include <string>

#include "widgets/stackedWidgets/musicManagementWidget/musicManagementWidgets/configurableSongItem.h"
#include "colors/colors.h"

configurableSongItem::configurableSongItem(std::map<std::string,std::string> songData, int height) : QWidget() {
  this->setStyleSheet(QString::fromStdString(std::format(R"(background-color: {}; border-radius:15px;)", colors::color2)));
  this->setFixedHeight(height);
  
  QVBoxLayout* topLayout = new QVBoxLayout(this);

  topLayout->addWidget(new QLabel("Song Item"));
}