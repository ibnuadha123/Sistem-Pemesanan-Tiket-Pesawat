#ifndef BOOKINGTAB_H
#define BOOKINGTAB_H

#include <QWidget>

class QSpinBox;
class QTextEdit;

class BookingTab : public QWidget {
    Q_OBJECT

public:
    explicit BookingTab(QWidget* parent = nullptr);

private slots:
    void onBookClicked();

private:
    QSpinBox* idInput;
    QSpinBox* passengerInput;
    QTextEdit* receiptView;
};

#endif