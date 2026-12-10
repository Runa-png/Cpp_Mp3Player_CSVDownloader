#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

#include "widgets/stackedWidgets/musicManagementWidget/musicManagementWidgets/songWindow.h"
#include "widgets/stackedWidgets/musicManagementWidget/musicManagementFunctions/pullMusicFiles.h"

#include "colors/colors.h"

using namespace std;

songSettingsWindow::songSettingsWindow(QWidget* parent) : QWidget(parent, Qt::Window) {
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

  idLabel = new QLabel();
  songNameLabel = new QLabel();
  artistNameLabel = new QLabel();
  albumNameLabel = new QLabel();

  mainLayout->addWidget(idLabel);
  mainLayout->addWidget(songNameLabel);
  mainLayout->addWidget(artistNameLabel);
  mainLayout->addWidget(albumNameLabel);

  topLayout->addWidget(mainWidget);

  qDebug() << "Parent:" << parentWidget();
}

void songSettingsWindow::changeData(song songClass) {
  idLabel->setText(QString::number(songClass.id));
  songNameLabel->setText(QString::fromStdString(songClass.songName));
  artistNameLabel->setText(QString::fromStdString(songClass.artistName));
  albumNameLabel->setText(QString::fromStdString(songClass.albumName));
  fileLocationLabel->setText(QString::fromStdString(songClass.fileLocation));
  
  this->show();
}