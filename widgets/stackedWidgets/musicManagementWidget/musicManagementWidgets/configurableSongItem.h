#pragma once

#include <QWidget>

#include <map>
#include <string>

class configurableSongItem : public QWidget {
  public:
    configurableSongItem(std::map<std::string,std::string>, int, int);
};