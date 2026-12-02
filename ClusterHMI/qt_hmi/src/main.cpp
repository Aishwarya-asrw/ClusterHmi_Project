#include "Application.h"
#include <qdebug.h>
int main(int argc, char* argv[])
{
    qInfo() << "main";
    Application::startApplication(argc, argv);
    return 0;
}



