#pragma once

#include <string>

#include <QWidget>
#include <QLabel>
#include <QPixmap>

#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"
#include "cppFunctions/sqlite3Wrapper/sqlite3wrapper.h"

class songSettingsWindow : public QWidget {
  Q_OBJECT

  signals:
    void SONGDELETED(std::string);
  
  public:
    explicit songSettingsWindow(QWidget* parent = nullptr);
    void changeData(song);
    void deleteButtonPressed();
    
    // Song Data
    song currentSongStruct;

    // Sql wrapper obj
    sqlite3wrapper sqlite3WrapperObject{"appData/database.db"};

    // Album Image Pixmap
    QPixmap albumImageWidget;

    // GUI Items
    QLabel* songNameLabel;
    QLabel* artistNameLabel;
    QLabel* albumImageLabel;
    QLabel* albumNameLabel;
};