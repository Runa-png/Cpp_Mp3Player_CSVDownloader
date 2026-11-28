#include <QWidget>
#include <QShowEvent>

#include <QVBoxLayout>
#include <QScrollArea>

class musicManagement : public QWidget {
  public:
    musicManagement();
    QVBoxLayout* topLayout;
    QVBoxLayout* scrollableAreaLayout;
  private:
    void findSongs();
    
  protected:
    void showEvent(QShowEvent* event);
};