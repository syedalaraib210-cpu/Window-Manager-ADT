#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QListWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QColorDialog>
#include <QInputDialog>
#include <QMessageBox>
#include <QPainter>
#include <QMouseEvent>
#include "windowmanager.h"

class Canvas : public QWidget {
    Q_OBJECT
public:
    WindowManager* wm;
    WindowNode* selectedNode = nullptr;

    Canvas(WindowManager* manager, QWidget* parent = nullptr) : QWidget(parent) {
        wm = manager;
        setMinimumSize(600, 400);
        setStyleSheet("background-color: #555;");
    }

    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        QList<WindowNode*> nodes;
        WindowNode* curr = wm->head;
        while (curr) {
            nodes.prepend(curr); 
            curr = curr->next;
        }

        for (WindowNode* node : nodes) {
            painter.setBrush(node->color);
            if (node == wm->head) {
                painter.setPen(QPen(Qt::yellow, 3));
            } else {
                painter.setPen(QPen(Qt::black, 1));
            }
            painter.drawRect(node->x, node->y, node->width, node->height);

            painter.fillRect(node->x, node->y, node->width, 20, QColor(0,0,0,150));
            painter.setPen(Qt::white);
            painter.drawText(node->x + 5, node->y + 14, node->title);
        }
    }

    void mousePressEvent(QMouseEvent* event) override {
        WindowNode* curr = wm->head;
        WindowNode* clicked = nullptr;
        while (curr) {
            QRect rect(curr->x, curr->y, curr->width, curr->height);
            if (rect.contains(event->pos())) {
                clicked = curr;
                break; 
            }
            curr = curr->next;
        }

        if (clicked) {
            wm->activateWindow(clicked);
            selectedNode = wm->head;
            emit windowActivated();
            update();
        }
    }

signals:
    void windowActivated();
};


class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    WindowManager wm;
    Canvas* canvas;
    QListWidget* windowList;
    int windowCounter = 1;

    MainWindow(QWidget* parent = nullptr) : QMainWindow(parent) {
        setWindowTitle("Window Manager - DSA Assignment 2");
        setMinimumSize(900, 550);

        QWidget* central = new QWidget(this);
        setCentralWidget(central);
        QHBoxLayout* mainLayout = new QHBoxLayout(central);

        canvas = new Canvas(&wm, this);
        mainLayout->addWidget(canvas, 3);

        QWidget* panel = new QWidget();
        panel->setMaximumWidth(220);
        QVBoxLayout* panelLayout = new QVBoxLayout(panel);

        QLabel* lbl = new QLabel("<b>Windows List</b>");
        panelLayout->addWidget(lbl);

        windowList = new QListWidget();
        panelLayout->addWidget(windowList);

        QPushButton* btnCreate = new QPushButton("Create Window");
        QPushButton* btnActivate = new QPushButton("Activate Selected");
        QPushButton* btnResize = new QPushButton("Resize Active");
        QPushButton* btnDelete = new QPushButton("Delete Selected");

        btnCreate->setStyleSheet("background:#4CAF50; color:white; padding:5px;");
        btnDelete->setStyleSheet("background:#f44336; color:white; padding:5px;");
        btnActivate->setStyleSheet("background:#2196F3; color:white; padding:5px;");
        btnResize->setStyleSheet("background:#FF9800; color:white; padding:5px;");

        panelLayout->addWidget(btnCreate);
        panelLayout->addWidget(btnActivate);
        panelLayout->addWidget(btnResize);
        panelLayout->addWidget(btnDelete);
        panelLayout->addStretch();

        QLabel* hint = new QLabel("<i>Click a window on canvas to activate it</i>");
        hint->setWordWrap(true);
        panelLayout->addWidget(hint);

        mainLayout->addWidget(panel, 1);

        connect(btnCreate, &QPushButton::clicked, this, &MainWindow::createWindow);
        connect(btnActivate, &QPushButton::clicked, this, &MainWindow::activateSelected);
        connect(btnResize, &QPushButton::clicked, this, &MainWindow::resizeActive);
        connect(btnDelete, &QPushButton::clicked, this, &MainWindow::deleteSelected);
        connect(canvas, &Canvas::windowActivated, this, &MainWindow::refreshList);

        wm.createWindow("Window 1", QColor(100, 149, 237), 50, 50);
        wm.createWindow("Window 2", QColor(144, 238, 144), 120, 80);
        wm.createWindow("Window 3", QColor(255, 165, 0), 200, 120);
        windowCounter = 4;
        refreshList();
    }

public slots:
    void createWindow() {
        QColor color = QColorDialog::getColor(Qt::blue, this, "Pick Window Color");
        if (!color.isValid()) return;

        QString title = QString("Window %1").arg(windowCounter++);
        int x = 30 + (windowCounter * 20) % 300;
        int y = 30 + (windowCounter * 15) % 200;
        wm.createWindow(title, color, x, y);
        refreshList();
        canvas->update();
    }

    void activateSelected() {
        int row = windowList->currentRow();
        if (row < 0) {
            QMessageBox::information(this, "Info", "Please select a window from the list.");
            return;
        }
        WindowNode* curr = wm.head;
        for (int i = 0; i < row && curr; i++) curr = curr->next;
        if (curr) {
            wm.activateWindow(curr);
            refreshList();
            canvas->update();
        }
    }

    void resizeActive() {
        if (!wm.head) {
            QMessageBox::information(this, "Info", "No windows to resize.");
            return;
        }
        bool ok;
        int w = QInputDialog::getInt(this, "Resize", "New Width:", wm.head->width, 50, 500, 10, &ok);
        if (!ok) return;
        int h = QInputDialog::getInt(this, "Resize", "New Height:", wm.head->height, 50, 400, 10, &ok);
        if (!ok) return;
        wm.resizeWindow(wm.head, w, h);
        refreshList();
        canvas->update();
    }

    void deleteSelected() {
        int row = windowList->currentRow();
        if (row < 0) {
            QMessageBox::information(this, "Info", "Please select a window.");
            return;
        }
        WindowNode* curr = wm.head;
        for (int i = 0; i < row && curr; i++) curr = curr->next;
        if (curr) {
            wm.deleteWindow(curr);
            refreshList();
            canvas->update();
        }
    }

    void refreshList() {
        windowList->clear();
        WindowNode* curr = wm.head;
        int i = 0;
        while (curr) {
            QString label = (i == 0) ?
                QString("★ %1 [ACTIVE]").arg(curr->title) :
                QString("  %1").arg(curr->title);
            windowList->addItem(label);
            curr = curr->next;
            i++;
        }
    }
};

#endif // MAINWINDOW_H
