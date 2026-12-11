#ifndef BOOKINGTAB_H
#define BOOKINGTAB_H

#include <QWidget>
#include "bookingqueue.h"

class QSpinBox;
class QTextEdit;
class QListWidget;

class BookingTab : public QWidget {
    Q_OBJECT

public:
    explicit BookingTab(QWidget* parent = nullptr);

private slots:
    void onBookClicked();
    void onProcessClicked();

private:
    void refreshQueue();
    void showReceipt(const BookingResult& r);

    QSpinBox* idInput;
    QSpinBox* passengerInput;
    QListWidget* queueView;
    QTextEdit* receiptView;
    BookingQueue queue;
};

#endif