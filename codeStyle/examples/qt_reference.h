#ifndef QT_REFERENCE_H
#define QT_REFERENCE_H

#include <QWidget>

class QPaintEvent;
class QPushButton;

class samplepanel : public QWidget
{
    Q_OBJECT

public:
    explicit samplepanel(QWidget *parent = nullptr);

signals:
    void sig_sample_requested(void);

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void slt_start_sample(void);

private:
    QPushButton *m_start;
};

#endif /* QT_REFERENCE_H */
