#pragma once

#include <QWidget>

#include <map>
#include <string>

#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"

class configurableSongItem : public QWidget {
  Q_OBJECT
  
  public:
    configurableSongItem(song, int, int);
    
    void manageSongButtonPressed();

    song globalSongData;

  signals:
    void showOptions(song selectedSong);
};