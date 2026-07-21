#ifndef NANOFENCE_CORE_STATS_HPP
#define NANOFENCE_CORE_STATS_HPP

#include <cstdint>
#include <cstddef>

namespace NanoFence {
namespace Core {

    class CacheInvisibleAccumulator {
    public:
        CacheInvisibleAccumulator() noexcept : count_(0), mean_(0.0), M2_(0.0) {}

        // Processes a new latency data point entirely inside registers
        void push(double value) noexcept {
            count_++;
            double delta = value - mean_;
            mean_ += delta / count_;
            double delta2 = value - mean_;
            M2_ += delta * delta2;
        }

        size_t count() const noexcept { return count_; }
        double mean() const noexcept { return mean_; }
        double variance() const noexcept { return count_ > 1 ? M2_ / (count_ - 1) : 0.0; }

    private:
        size_t count_;
        double mean_;
        double M2_;
    };

} // namespace Core
} // namespace NanoFence

#endif // NANOFENCE_CORE_STATS_HPP