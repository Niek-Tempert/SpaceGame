#include "time_provider.hpp"

TimeProvider::TimeProvider(const f64* time, const f64* deltaTime) {
	m_time = time;
	m_deltaTime = deltaTime;
}

TimeProvider::TimeProvider(const TimeProvider* provider) {
	m_time = provider->m_time;
	m_deltaTime = provider->m_deltaTime;
}

f64 TimeProvider::getTime() const {
	return *m_time;
}

f64 TimeProvider::getDeltaTime() const {
	return *m_deltaTime;
}
