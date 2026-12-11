#ifndef HEAPTAB_H
#define HEAPTAB_H

#include <QWidget>
#include "ticketheap.h"

class QLabel;
class QListWidget;

class HeapTab : public QWidget {
    Q_OBJECT

public:
    explicit HeapTab(QWidget* parent = nullptr);

private slots:
    void onPopClicked();
    void onResetClicked();

private:
    void refreshView();

    QLabel* topLabel;
    QListWidget* listView;
    TicketHeap heap;
};

#endif