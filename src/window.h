#include "monitor.h"
#include <QWidget>
#include <QLabel>

/*
class View : public QWidget
{
    Q_OBJECT
public:
    explicit View(QWidget * parent = nullptr);
};
*/


class Data : public QWidget 
{
    Q_OBJECT

private:
    Monitor monitor;
    QLabel * lbl = nullptr;
public:
    explicit Data(QWidget * parent = nullptr);
    void Update();
};