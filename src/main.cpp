#include "monitor.h"
#include "window.h"
#include <QApplication>

int main(int argc, char * argv[])
{
    QApplication app(argc, argv);

    Data kek;

    kek.show();
    
    app.exec();
}