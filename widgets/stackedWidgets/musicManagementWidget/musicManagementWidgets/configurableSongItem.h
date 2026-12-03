#pragma once

#include <QWidget>

#include <map>
#include <string>

struct song;
class configurableSongItem : public QWidget {
  public:
    configurableSongItem(song, int, int);
};