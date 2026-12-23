#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>

#include <QPixmap>

#include "cppFunctions/extractSongArt/extractSongArt.h"
#include "widgets/stackedWidgets/playlistManagement/create/createPlaylist.h"
#include "cppFunctions/checkFileExists/checkFileExists.h"
#include "colors/colors.h"
#include "cppFunctions/mergeSort/sortVect.h"
#include "widgets/stackedWidgets/playlistManagement/functions/createPlaylist/createPlaylistFunction.h"

#include <vector>
#include <map>
#include <string>
#include <iostream>

using namespace std;

createPlaylist::createPlaylist() : QWidget() {
  QVBoxLayout* topLayout = new QVBoxLayout(this);
  topLayout->setContentsMargins(0,0,0,0);

  // Other controls
  QWidget* otherControlWidget = new QWidget();
  QVBoxLayout* otherControlLayout = new QVBoxLayout(otherControlWidget);

    // Playlist controls
    int playlistControlWidgetHeight = 30;
    
    QWidget* playlistControlWidget = new QWidget();
    QHBoxLayout* playlistControlsLayout = new QHBoxLayout(playlistControlWidget);
    playlistControlsLayout->setContentsMargins(0,0,0,0);

    // Playlist name input
    playlistNameInput = new QLineEdit();
    playlistNameInput->setFixedHeight(playlistControlWidgetHeight);
    playlistNameInput->setPlaceholderText("Playlist Name");
    playlistNameInput->setStyleSheet(QString::fromStdString(format(R"(
      color: {};
      font-size: 13px;
      font-weight: 600;

      background-color: {};
      border-radius: 10px;
      padding-left: 5px;
    )", colors::text1, colors::color4)));
    playlistControlsLayout->addWidget(playlistNameInput);

    // Add all songs to playlist
    QPushButton* addAllPlaylistButton = new QPushButton("Add All");
    addAllPlaylistButton->setFixedSize(120, playlistControlWidgetHeight);
    addAllPlaylistButton->setCursor(Qt::PointingHandCursor);
    addAllPlaylistButton->setStyleSheet(QString::fromStdString(format(R"(
      color: {};
      font-size: 16px;
      font-weight: 600;

      background-color: {};
      border-radius: 7px;
    )", colors::text3, colors::color4)));
    playlistControlsLayout->addWidget(addAllPlaylistButton);

    // Remove all songs to playlist
    QPushButton* removeAllPlaylistButton = new QPushButton("Remove All");
    removeAllPlaylistButton->setFixedSize(120, playlistControlWidgetHeight);
    removeAllPlaylistButton->setCursor(Qt::PointingHandCursor);
    removeAllPlaylistButton->setStyleSheet(QString::fromStdString(format(R"(
      color: {};
      font-size: 16px;
      font-weight: 600;

      background-color: {};
      border-radius: 7px;
    )", colors::text3, colors::color4)));
    playlistControlsLayout->addWidget(removeAllPlaylistButton);

    // Add song to playlist widget
    QPushButton* playlistCreateButton = new QPushButton("Create");
    playlistCreateButton->setFixedSize(120, playlistControlWidgetHeight);
    playlistCreateButton->setCursor(Qt::PointingHandCursor);
    playlistCreateButton->setStyleSheet(QString::fromStdString(format(R"(
      color: {};
      font-size: 16px;
      font-weight: 600;

      background-color: {};
      border-radius: 7px;
    )", colors::text1, colors::color5)));
    playlistControlsLayout->addWidget(playlistCreateButton);


    otherControlLayout->addWidget(playlistControlWidget);

    // Sort Options
    int sortOptionsWidgetHeight = 30;
    
    QWidget* sortOptionsWidget = new QWidget();
    QHBoxLayout* sortOptionsLayout = new QHBoxLayout(sortOptionsWidget);
    sortOptionsLayout->setContentsMargins(0,0,0,0);
    
    QLineEdit* playlistSortFilter = new QLineEdit();
    playlistSortFilter->setStyleSheet(QString::fromStdString(format(R"(
      color: {};
      font-size: 13px;
      font-weight: 600;

      background-color: {};
      border-radius: 10px;
      padding-left: 5px;
    )", colors::text1, colors::color4)));
    playlistSortFilter->setFixedHeight(sortOptionsWidgetHeight);

    playlistFilterOptions = new QComboBox();
    playlistFilterOptions->setStyleSheet(QString::fromStdString(std::format(R"(
      QComboBox {{
        color: {};
        background-color: {};
        font-size 15px;
        font-weight: 600;
        border: none;
        padding-left:5px;
      }}

      QComboBox QAbstractItemView {{
        color: {};
        background-color: {};
        font-size: 15px;
        font-weight: 600;
        padding-left: 5px;

        selection-background-color: {};
      }}
    )", colors::text1, colors::color5, colors::text1, colors::color5, colors::color1)));
    playlistFilterOptions->setFixedSize(120, sortOptionsWidgetHeight);
    playlistFilterOptions->addItem("ID");
    playlistFilterOptions->addItem("Song Name");
    playlistFilterOptions->addItem("Artist Name");
    playlistFilterOptions->addItem("Album Name");
    playlistFilterOptions->setCurrentIndex(1);

    sortOptionsLayout->addWidget(playlistSortFilter);
    sortOptionsLayout->addWidget(playlistFilterOptions);

    otherControlLayout->addWidget(sortOptionsWidget);
  
  // Connections
  connect(playlistCreateButton, &QPushButton::clicked, this, [this](){ createPlaylistButtonPressed(); });
  connect(playlistFilterOptions, &QComboBox::currentIndexChanged, this, [this](){ dropDownChanged();});
  connect(addAllPlaylistButton, &QPushButton::clicked, this, [this](){ affectAllButtonPressed(true); });
  connect(removeAllPlaylistButton, &QPushButton::clicked, this, [this](){ affectAllButtonPressed(false); });
  
  // Scrollable Area
  QScrollArea* scrollableAreaWidget = new QScrollArea();
  QWidget* scrollableWidget = new QWidget();
  scrollableLayout = new QVBoxLayout(scrollableWidget);
  scrollableLayout->setContentsMargins(0,0,0,0);
  scrollableLayout->setAlignment(Qt::AlignTop);

  scrollableAreaWidget->setWidgetResizable(true);
  scrollableAreaWidget->setWidget(scrollableWidget);

  // Add widgets to top level
  topLayout->addWidget(otherControlWidget);
  topLayout->addWidget(scrollableAreaWidget);
}

void createPlaylist::createPlaylistButtonPressed() {    
  cout << "Making playlist" << endl;
  cout << "Size of playlist: " << playlist.size() << endl;
  
  string playlistName = playlistNameInput->text().toStdString();
  addResponseData playlistCreateResponse = addSongsToPlaylist(playlist, playlistName);

  string concatErrorMessage = to_string(playlistCreateResponse.statusCode) + " : " + playlistCreateResponse.message;
  cout << concatErrorMessage << endl;
  
  if (playlistCreateResponse.statusCode > 0) {
    playlistNameInput->setText(QString::fromStdString(concatErrorMessage));
  } else {
    affectAllButtonPressed(false); // Remove everything from the playlist, after success
    emit PLAYLISTCREATED();
  }
}

void createPlaylist::affectAllButtonPressed(bool addAll) {
  if (addAll) {
    for (songItem*& songWidgetClass : displayedWidgets) {
      songWidgetClass->guaranteedOptionPress(true);
    }
  } else {
    for (songItem*& songWidgetClass : displayedWidgets) {
      songWidgetClass->guaranteedOptionPress(false);
    }
  }
}

void createPlaylist::dropDownChanged() {
  sortVector sortVectorClass = sortVector(songVector, convertKey(playlistFilterOptions->currentText().toStdString()));

  songVector = sortVectorClass.start();

  writeWidgets();
}

string createPlaylist::convertKey(string userFriendlyKey) {
  map<string, string> keyMap = {{"ID", "id"}, {"Song Name", "songName"}, {"Artist Name", "artistName"}, {"Album Name", "albumName"}};
  string key = keyMap.at(userFriendlyKey);

  return key;
}

void createPlaylist::searchSongs() {
  sqlite3WrapperObject.execute("SELECT * FROM songs");
  
  vector<song> songDataVector;
  for (map<string, string> songDataMap : sqlite3WrapperObject.vectorMap) {
    if (checkFileExists(songDataMap.at("fileLocation"))) {
      song songDataItem = song(stoi(songDataMap.at("id")), songDataMap.at("songName"), songDataMap.at("artistName"), songDataMap.at("albumName"), songDataMap.at("fileLocation"));
      songDataVector.push_back(songDataItem);
    }
  }

  songVector = songDataVector;
}

void createPlaylist::deleteWidgets() {
  for (songItem* widget : displayedWidgets) {
    widget->deleteLater();
  }
  displayedWidgets.clear();
}

void createPlaylist::writeWidgets() {
  deleteWidgets();
  
  for (song songDataItem : songVector) {
    songItem* songWidget = new songItem(songDataItem, this);

    connect(songWidget, &songItem::ADDSONGTOPLAYLIST, this, [this](song songData, string option){changePlaylist(songData, option);});

    scrollableLayout->addWidget(songWidget);
    displayedWidgets.push_back(songWidget);
  }
}

void createPlaylist::changePlaylist(song songItem, string option) {
  if (option == "add") {
    playlist.push_back({songItem.id, songItem});
  } else {
    // Delete the item from the playlist
    for (size_t index = 0 ; index != playlist.size() ; index++ ) {
      if (playlist.at(index).id == songItem.id) {
        playlist.erase(playlist.begin() + index);
        break;
      }
    }
  }
}

void createPlaylist::showEvent(QShowEvent* event) {
  searchSongs();
  dropDownChanged(); // This effectively sorts the widgets by whatever the dropdown is set at on runtime
  writeWidgets();
}

songItem::songItem(song songData, QWidget* parent) : QWidget(parent) {
  songClassObject = songData;
  
  QVBoxLayout* mainLayout = new QVBoxLayout(this);
  
  QWidget* topWidget = new QWidget();
  int height = 100;
  topWidget->setFixedHeight(height);
  topWidget->setStyleSheet(QString::fromStdString(format(R"(
    background-color: {};
    border-radius: 15px;  
  )", colors::color4)));
  
  QHBoxLayout* topLayout = new QHBoxLayout(topWidget);

  // Album Image
  QLabel* albumImage = new QLabel();
  QPixmap albumImagePixmap = extractArt(songData.fileLocation, 20);
  albumImagePixmap = albumImagePixmap.scaled(height-20,height-20,Qt::KeepAspectRatio,Qt::SmoothTransformation);
  albumImage->setPixmap(albumImagePixmap);

  // Song Details
  QWidget* songDetailsWidget = new QWidget();
  QVBoxLayout* songDetailsLayout = new QVBoxLayout(songDetailsWidget);
  songDetailsLayout->setContentsMargins(0,0,0,0);

  QLabel* songNameLabel = new QLabel(QString::fromStdString(songData.songName));
  songNameLabel->setStyleSheet(QString::fromStdString(format(R"(
    color: {};
    font-size: 17px;
    font-weight: 700;
  )", colors::text1)));
  
  QLabel* songArtistLabel = new QLabel(QString::fromStdString(songData.artistName));
  songArtistLabel->setStyleSheet(QString::fromStdString(format(R"(
    color: {};
    font-size: 13px;
    font-weight: 700;
  )", colors::text2)));
  
  QLabel* songAlbumLabel = new QLabel(QString::fromStdString(songData.albumName));
  songAlbumLabel->setStyleSheet(QString::fromStdString(format(R"(
    color: {};
    font-size: 10px;
    font-weight: 700;
  )", colors::text3)));

  songDetailsLayout->addWidget(songNameLabel);
  songDetailsLayout->addWidget(songArtistLabel);
  songDetailsLayout->addWidget(songAlbumLabel);

  // Add song to playlist widget
  playlistAddButton = new QPushButton("Add");
  playlistAddButton->setFixedSize(height-20, height-20);
  playlistAddButton->setCursor(Qt::PointingHandCursor);
  playlistAddButton->setStyleSheet(QString::fromStdString(format(R"(
    color: {};
    font-size: 17px;
    font-weight: 600;

    background-color: {};
    border-radius: 15px;
  )", colors::text1, colors::color5)));

  connect(playlistAddButton, &QPushButton::clicked, this, [this, songData](){ playlistButtonPressed(songData); });
  
  // Add widgets to the topLayout
  topLayout->addWidget(albumImage);
  topLayout->addWidget(songDetailsWidget, 1);
  topLayout->addWidget(playlistAddButton);

  mainLayout->addWidget(topWidget);
}

void songItem::playlistButtonPressed(song songItem) {
  if (addedToPlaylist) { // Remove the song from the playlist    
    playlistAddButton->setStyleSheet(QString::fromStdString(format(R"(
      color: {};
      font-size: 17px;
      font-weight: 600;

      background-color: {};
      border-radius: 15px;
    )", colors::text1, colors::color5)));

    playlistAddButton->setText("Add");

    emit ADDSONGTOPLAYLIST(songItem, "remove");
  } else { // Add the song to the playlist
    playlistAddButton->setStyleSheet(QString::fromStdString(format(R"(
      color: {};
      font-size: 13px;
      font-weight: 600;

      background-color: {};
      border-radius: 15px;
    )", colors::badText, colors::color5)));

    playlistAddButton->setText("Remove \n From \n Playlist");

    emit ADDSONGTOPLAYLIST(songItem, "add");
  }

  addedToPlaylist = (!addedToPlaylist);
}

// For if the user pressed a button that requires applying to all songs
void songItem::guaranteedOptionPress(bool option) {
  if (addedToPlaylist == option) { // I think this saves on resources?
    return;
  }
  
  if (!option) { // False , Remove songs
    playlistAddButton->setStyleSheet(QString::fromStdString(format(R"(
      color: {};
      font-size: 17px;
      font-weight: 600;

      background-color: {};
      border-radius: 15px;
    )", colors::text1, colors::color5)));

    playlistAddButton->setText("Add");

    emit ADDSONGTOPLAYLIST(songClassObject, "remove");
  } else { // True , Add songs
    playlistAddButton->setStyleSheet(QString::fromStdString(format(R"(
      color: {};
      font-size: 13px;
      font-weight: 600;

      background-color: {};
      border-radius: 15px;
    )", colors::badText, colors::color5)));

    playlistAddButton->setText("Remove \n From \n Playlist");

    emit ADDSONGTOPLAYLIST(songClassObject, "add");
  }

  addedToPlaylist = (option);
}