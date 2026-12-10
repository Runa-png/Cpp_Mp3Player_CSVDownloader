#pragma once

#include <QWidget>
#include <QLabel>

#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"

class songSettingsWindow : public QWidget {
  public:
    explicit songSettingsWindow(QWidget* parent = nullptr);
    void changeData(song);

    // GUI Items
    QLabel* idLabel;
    QLabel* songNameLabel;
    QLabel* artistNameLabel;
    QLabel* albumNameLabel;
};