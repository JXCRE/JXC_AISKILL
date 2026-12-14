#include "cpp_reference.h"

#include <stddef.h>
#include <stdint.h>

static constexpr size_t max_sample_count = 16;

//----------------------------------------------------------------------------------------------------采样缓冲管理
samplebuffer::samplebuffer(void)
    : m_samples{}, m_sample_count(0)
{
}

void samplebuffer::clear_samples(void)
{
    for(size_t i=0; i<max_sample_count; i++){
        m_samples[i] = 0;
    }
    m_sample_count = 0;
}

bool samplebuffer::append_sample(uint16_t value)
{
    if(m_sample_count >= max_sample_count){
        return false;
    }

    m_samples[m_sample_count] = value;
    m_sample_count += 1;
    return true;
}

//----------------------------------------------------------------------------------------------------缓冲数据访问
uint16_t *samplebuffer::get_buffer(void)
{
    if(m_sample_count == 0){
        return nullptr;
    }
    return m_samples;
}

samplebuffer &samplebuffer::get_instance(void)
{
    return *this;
}

size_t samplebuffer::get_sample_count(void) const
{
    return m_sample_count;
}
