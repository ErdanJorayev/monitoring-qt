#include "monitor.h"
#include <QWidget>
#include <QLabel>


// Класс для отображение данных
class Page : public QWidget 
{
    Q_OBJECT

private:
    Monitor monitor;
    QLabel * lbl = nullptr;
    QTimer * timer = nullptr;
public:
    int flag = 0;
    explicit Page(QWidget * parent = nullptr);
    void Update();
};




// Класс для каркаса меню
class View : public QWidget
{
    Q_OBJECT
public:
    explicit View(QWidget * parent = nullptr);

    View(const View &) = delete;
    View & operator=(const View &) = delete;
    View(View &&) = delete;
    View & operator=(View &&) = delete;
    
};
