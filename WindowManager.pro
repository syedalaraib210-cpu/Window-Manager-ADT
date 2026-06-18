#ifndef WINDOWMANAGER_H
#define WINDOWMANAGER_H

#include <QString>
#include <QColor>
struct WindowNode {
    QString title;
    QColor color;
    int width, height;
    int x, y;

    WindowNode* prev;
    WindowNode* next;

    WindowNode(QString t, QColor c, int w, int h, int px, int py) {
        title = t;
        color = c;
        width = w;
        height = h;
        x = px;
        y = py;
        prev = nullptr;
        next = nullptr;
    }
};

class WindowManager {
public:
    WindowNode* head; 
    int count;

    WindowManager() {
        head = nullptr;
        count = 0;
    }
    void createWindow(QString title, QColor color, int x, int y) {
        WindowNode* newWin = new WindowNode(title, color, 200, 150, x, y);
        if (head == nullptr) {
            head = newWin;
        } else {
            newWin->next = head;
            head->prev = newWin;
            head = newWin;
        }
        count++;
    }
    void activateWindow(WindowNode* node) {
        if (node == head) return; 
        if (node->prev) node->prev->next = node->next;
        if (node->next) node->next->prev = node->prev;
        node->prev = nullptr;
        node->next = head;
        if (head) head->prev = node;
        head = node;
    }

    void deleteWindow(WindowNode* node) {
        if (node->prev) node->prev->next = node->next;
        if (node->next) node->next->prev = node->prev;
        if (node == head) head = node->next;
        delete node;
        count--;
    }

    void resizeWindow(WindowNode* node, int w, int h) {
        node->width = w;
        node->height = h;
    }

    ~WindowManager() {
        WindowNode* curr = head;
        while (curr) {
            WindowNode* temp = curr->next;
            delete curr;
            curr = temp;
        }
    }
};

#endif // WINDOWMANAGER_H
