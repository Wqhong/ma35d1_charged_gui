#include <QApplication>
#include "app/applicationcontroller.h"

int main(int argc, char *argv[]){
    // 创建Qt应用程序实例
    QApplication a(argc, argv);
    
    // 创建应用程序控制器
    ApplicationController controller(&a);
    
    // 初始化应用程序
    if (controller.initialize()) {
        // 启动应用程序
        return controller.start();
    }
    
    return -1;
}