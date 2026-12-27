#include "window.h"
#include "monitor.h"
#include <QTabWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QStackedWidget>
#include <QString>
#include <QTimer>
/*
View::View(QWidget * parent) : QWidget(parent)
{
    auto * menu = new QListWidget(this);     // Меню выбора
    auto * pages = new QStackedWidget(this); // Выбранная страница

    menu->addItem("CPU");
    menu->addItem("RAM");
    menu->setFixedWidth(50); // Ширина окна списка

    pages->addWidget(new QLabel("CPU"));
    pages->addWidget(new QLabel("RAM"));

    connect(menu, &QListWidget::currentRowChanged,
            pages, &QStackedWidget::setCurrentIndex);
    
    auto * layout = new QHBoxLayout(this);
    layout->addWidget(menu);
    layout->addWidget(pages);
}
*/


// Короче для начала берем данные из sample()
// Потом отображаем их
// Данные будут обновляться каждым вызовом sample()
// Следовательно sample() надо вызывать по таймеру
// Объект монитор создаем один раз и обновляем его данные через sample()  


Data::Data(QWidget * parent) : QWidget(parent)
{
    lbl = new QLabel(this);
    auto * layout = new QVBoxLayout(this);
    layout->addWidget(lbl);

    auto * timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &Data::Update);
    timer->start(1000);
    Update();
}

void Data::Update()
{
    lbl->setText(QString("CPU: %1%").arg(monitor.sample().cpuPercent));
}
