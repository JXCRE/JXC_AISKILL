#include "qt_reference.h"

#include <QPaintEvent>
#include <QPushButton>
#include <QString>

#include <stdint.h>

#include "cpp_reference.h"

static const uint32_t sample_interval = 100;

//----------------------------------------------------------------------------------------------------采样界面初始化
samplepanel::samplepanel(QWidget *parent)
    : QWidget(parent)
{
    m_start = new QPushButton(QStringLiteral("开始"), this);
    m_start->setObjectName(QStringLiteral("start"));
    m_start->setProperty("sampleinterval", sample_interval);
    connect(m_start, &QPushButton::clicked, this, &samplepanel::slt_start_sample);
}

//----------------------------------------------------------------------------------------------------采样信号与槽
void samplepanel::slt_start_sample(void)
{
    samplebuffer samples;
    if(samples.append_sample(0)){
        emit sig_sample_requested();
    }
}

//----------------------------------------------------------------------------------------------------界面绘制
void samplepanel::paintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);
}
