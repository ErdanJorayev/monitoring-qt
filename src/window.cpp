#include "window.h"
#include "monitor.h"
#include <QTabWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QStackedWidget>
#include <QString>
#include <QTimer>
#include <cstdint>


View::View(QWidget * parent) : QWidget(parent)
{
    auto * menu = new QListWidget(this);     // Меню выбора
    auto * pages = new QStackedWidget(this); // Выбранная страница

    // Создание меню
    menu->addItem("CPU");
    menu->addItem("RAM");
    menu->setFixedWidth(50); // Ширина окна списка

    auto * data = new Page(this);

    // Добавление страниц
    pages->addWidget(data);
    pages->

    /*
    // Соединение индекса выбора меню со страницей
    connect(menu, &QListWidget::currentRowChanged,
            pages, &QStackedWidget::setCurrentIndex);
    */
    
    connect(menu, &QListWidget::currentRowChanged,
            pages, [data, pages](int n)
        {
            data->flag = n;
            pages->setCurrentIndex(0);
        });
    
    // Размещение виджетов
    auto * layout = new QHBoxLayout(this);
    layout->addWidget(menu);
    layout->addWidget(pages);
}


Page::Page(QWidget * parent) : QWidget(parent)
{
    timer = new QTimer(this);  // Таймер
    lbl = new QLabel(this);
    connect(timer, &QTimer::timeout, this, &Page::Update);

    timer->start(1000);
}

void Page::Update()
{
    if (flag == 0)
    {
        lbl->setText(QString("CPU: %1%").arg(monitor.sample().cpuPercent));
    }
    else if (flag == 1)
    {
        auto rm = monitor.sample().ramPercent;
        double used = rm.total - rm.available;
        lbl->setText(QString("RAM: %1%").arg(static_cast<uint64_t>((used / rm.total) * 100.0)));
    }
}
