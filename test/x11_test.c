#include <X11/Xlib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    Display *display;
    Window window;
    XEvent event;
    char *msg = "Hello X11!";
    int screen;

    // 打开与X服务器的连接
    display = XOpenDisplay(NULL);
    if (display == NULL) {
        fprintf(stderr, "无法打开X显示器\n");
        exit(1);
    }

    screen = DefaultScreen(display);
    // 创建窗口
    window = XCreateSimpleWindow(display, RootWindow(display, screen),
                                10, 10, 400, 300, 1, 
                                BlackPixel(display, screen),
                                WhitePixel(display, screen));

    // 注册事件
    XSelectInput(display, window, ExposureMask | KeyPressMask | ButtonPressMask);

    // 显示窗口
    XMapWindow(display, window);

    // 主事件循环
    while (1) {
        XNextEvent(display, &event);

        // 窗口暴露事件
        if (event.type == Expose) {
            XFillRectangle(display, window, DefaultGC(display, screen), 20, 20, 10, 10);
            XDrawString(display, window, DefaultGC(display, screen), 50, 50, msg, strlen(msg));
        }

        // 按键事件或鼠标点击事件 - 退出程序
        if (event.type == KeyPress || event.type == ButtonPress) {
            break;
        }
    }

    // 关闭与X服务器的连接
    XCloseDisplay(display);
    return 0;
}