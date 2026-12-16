#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPixmap>

#include "widgets/stackedWidgets/musicManagementWidget/musicManagementWidgets/songWindow.h"
#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"
#include "cppFunctions/extractSongArt/extractSongArt.h"
#include "cppFunctions/checkFileExists/checkFileExists.h"

#include "colors/colors.h"

#include <iostream>
#include <cstdio>

using namespace std;

songSettingsWindow::songSettingsWindow(QWidget* parent) : QWidget(parent, Qt::Window) {
  this->setMinimumWidth(400);
  this->setMinimumHeight(300);
  
  QVBoxLayout* topLayout = new QVBoxLayout(this);
  this->setStyleSheet(QString::fromStdString(format(R"(
    background-color: {};
  )", colors::color3)));

  QWidget* mainWidget = new QWidget();

  mainWidget->setStyleSheet(QString::fromStdString(format(R"(
    background-color: {};
    border-radius: 20px;  
  )", colors::color2)));

  QVBoxLayout* mainLayout = new QVBoxLayout(mainWidget);

  // Song Details Widget
  QWidget* songDetailsWidget = new QWidget();
  songDetailsWidget->setMinimumHeight(250);
  QVBoxLayout* songDetailLayout = new QVBoxLayout(songDetailsWidget);
  songDetailLayout->setAlignment(Qt::AlignCenter);

  // Song name layout
  QWidget* songNameWidget = new QWidget();
  QVBoxLayout* songNameLayout = new QVBoxLayout(songNameWidget);

  songNameLabel = new QLabel();
  songNameLabel->setAlignment(Qt::AlignCenter);
  songNameLabel->setStyleSheet(QString::fromStdString(format(R"(
    color: {};
    font-weight: 600;
    font-size: 20px;  
  )", colors::text1)));

  songNameLayout->addWidget(songNameLabel);

  // Album image layout
  QWidget* albumImageWidget = new QWidget();
  QVBoxLayout* albumImageLayout = new QVBoxLayout(albumImageWidget);

  albumImageLabel = new QLabel();

  albumImageLayout->addWidget(albumImageLabel);
  
  // Artist name layout
  QWidget* artistNameWidget = new QWidget();
  QVBoxLayout* artistNameLayout = new QVBoxLayout(artistNameWidget);

  artistNameLabel = new QLabel();
  artistNameLabel->setAlignment(Qt::AlignCenter);
  artistNameLabel->setStyleSheet(QString::fromStdString(format(R"(
    color: {};
    font-weight: 600;
    font-size: 17px;  
  )", colors::text2)));

  artistNameLayout->addWidget(artistNameLabel);
  
  // Album Name
  QWidget* albumNameWidget = new QWidget();
  QVBoxLayout* albumNameLayout = new QVBoxLayout(albumNameWidget);

  albumNameLabel = new QLabel();
  albumNameLabel->setAlignment(Qt::AlignCenter);
  albumNameLabel->setStyleSheet(QString::fromStdString(format(R"(
    color: {};
    font-weight: 600;
    font-size: 15px;  
  )", colors::text3)));

  albumNameLayout->addWidget(albumNameLabel);

  // Add song details to the song DetailLayout, which is added to the main window
  songDetailLayout->addWidget(songNameWidget);
  songDetailLayout->addWidget(artistNameWidget);
  songDetailLayout->addWidget(albumNameWidget);

  // Song Management Buttons
  QWidget* songManagementWidget = new QWidget();
  QHBoxLayout* songManagementLayout = new QHBoxLayout(songManagementWidget);

  QPushButton* deleteSongButton = new QPushButton("Delete");
  deleteSongButton->setStyleSheet(QString::fromStdString(format(R"(
    background-color: {};
    color: {};
    border-radius: 10px;
    font-size: 20px;
    font-weight: 600;
  )", colors::color4, colors::text1)));
  deleteSongButton->setFixedHeight(75);
  deleteSongButton->setCursor(Qt::PointingHandCursor);

  connect(deleteSongButton, &QPushButton::clicked, this, [this](){deleteButtonPressed();});

  songManagementLayout->addWidget(deleteSongButton);

  // Form the windows widgets
  QHBoxLayout* imageDetailsContainer = new QHBoxLayout();
  imageDetailsContainer->addWidget(albumImageWidget);
  imageDetailsContainer->addWidget(songDetailsWidget);
  mainLayout->addLayout(imageDetailsContainer);

  mainLayout->addWidget(songManagementWidget);

  topLayout->addWidget(mainWidget);
}

void songSettingsWindow::changeData(song songClass) {
  currentSongStruct = songClass;

  songNameLabel->setText(QString::fromStdString(songClass.songName));
  artistNameLabel->setText(QString::fromStdString(songClass.artistName));
  albumNameLabel->setText(QString::fromStdString(songClass.albumName));

  QPixmap albumImagePixmap = extractArt(songClass.fileLocation, 20);
  albumImagePixmap = albumImagePixmap.scaled(140,140,Qt::KeepAspectRatio,Qt::SmoothTransformation);
  albumImageLabel->setPixmap(albumImagePixmap);
  
  this->show();
}

void songSettingsWindow::deleteButtonPressed() {
  // Check whether the song actually exists
  sqlite3WrapperObject.execute("SELECT * FROM songs WHERE fileLocation = ?", currentSongStruct.fileLocation);
  
  cout << "Amount of files found: " << sqlite3WrapperObject.vectorMap.size() << endl;
  
  // Delete the song from database now we know it exists
  if (sqlite3WrapperObject.vectorMap.size() > 0) {
    sqlite3WrapperObject.execute("DELETE FROM songs WHERE fileLocation = ?", currentSongStruct.fileLocation);
  }

  // And probably a good idea to check if the file actually exists
  if (checkFileExists(currentSongStruct.fileLocation)) {
    remove((currentSongStruct.fileLocation).c_str());
  }

  // musicManagement.cpp picks up this signal
  emit SONGDELETED(currentSongStruct.fileLocation);

  this->close();
}

