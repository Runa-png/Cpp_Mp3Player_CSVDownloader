#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>

#include <map>
#include <string>

#include "widgets/stackedWidgets/musicManagementWidget/musicManagementWidgets/configurableSongItem.h"

configurableSongItem::configurableSongItem(std::map<std::string,std::string> songData, int height) : QWidget() {
  QVBoxLayout* topLayout = new QVBoxLayout(this);

  topLayout->addWidget(new QLabel("Song Item"));
}