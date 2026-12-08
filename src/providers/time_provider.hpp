#pragma once

#include <common/types.h>

class TimeProvider {
public:
    TimeProvider(const f64* time, const f64* deltaTime);
    TimeProvider(const TimeProvider* provider);

protected:
    f64 getTime() const;
    f64 getDeltaTime() const;

private:
    const f64* m_time;
    const f64* m_deltaTime;
};
