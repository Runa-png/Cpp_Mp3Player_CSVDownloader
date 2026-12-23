#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include "colors/colors.h"
#include "widgets/mainWindowWidgets/middleWidget/left/middleLeftWidget.h"

#include <stddef.h>
#include <string>
#include <map>
#include <vector>
#include <iostream>
using namespace std;

middleLeftWidget::middleLeftWidget() : QWidget() {
  QVBoxLayout* topLayout = new QVBoxLayout(this);
  topLayout->setContentsMargins(0,0,0,0);

  QWidget* mainWidget = new QWidget();
  mainWidget->setFixedWidth(80);
  mainWidget->setStyleSheet(QString::fromStdString(
    std::format(R"(
      background-color: {};
    )", colors::color2
  )
  ));

  topLayout->addWidget(mainWidget); 
}

vector<playlist> middleLeftWidget::fetchPlaylists() {
  cout << "Fetching playlists" << endl;

  vector<playlist> playlistVector;
  
  // Pull all of the data in the table playlistIDs
  sqlite3wrapperObject.execute("SELECT * FROM playlistIDs");

  // No playlists created
  if (!(sqlite3wrapperObject.vectorMap.size() > 0)) { // There are no playlists
    return {};
  }

  // Format the data into the struct playlist
  for (map<string, string>& playlistData : sqlite3wrapperObject.vectorMap) {
    playlistVector.push_back(playlist(playlistData.at("playlistName"), stoi(playlistData.at("id")), playlistData.at("albumImage")));
  }

  return playlistVector;
}

vector<playlist> middleLeftWidget::findMissingOrAddedPlaylists(vector<playlist> playlistVector) {
  vector<playlist> widgetsToAdd;
  for (size_t newIndex = 0 ; newIndex < playlistVector.size() ; newIndex++) {
    if (checkIfIntegerInVector(playlistVector.at(newIndex).playlistID, playlistIDVector)) {
      // Widget is in the vector
      cout << "Already showing " << playlistVector.at(newIndex).playlistName << endl;
    } else {
      // Widget is not being shown
      widgetsToAdd.push_back(playlistVector.at(newIndex));
    }
  }

  return widgetsToAdd;
}

bool checkIfIntegerInVector(int integer, vector<int> integerVector) {
  for (int vectorInteger : integerVector) {
    if (integer == vectorInteger) {
      return true;
    }
  }
  return false;
}

void middleLeftWidget::reload() {
  vector<playlist> playlists = fetchPlaylists();
  vector<playlist> changedPlaylists = findMissingOrAddedPlaylists(playlists);
}

void middleLeftWidget::showEvent(QShowEvent* event) {
  reload();
}
