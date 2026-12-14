#ifndef CPP_REFERENCE_H
#define CPP_REFERENCE_H

#include <stddef.h>
#include <stdint.h>

class samplebuffer
{
public:
    samplebuffer(void);
    void clear_samples(void);
    bool append_sample(uint16_t value);
    uint16_t *get_buffer(void);
    samplebuffer &get_instance(void);
    size_t get_sample_count(void) const;

private:
    uint16_t m_samples[16];
    size_t m_sample_count;
};

#endif /* CPP_REFERENCE_H */
