#include "network/rdma_bypass.hpp"
#include "platform/timer.hpp"

namespace NanoFence {
namespace Network {

bool register_user_space_buffer(void* addr, size_t length, RDMABufferHandle* out_handle) noexcept {
    if (!addr || length == 0 || !out_handle) return false;
    
    out_handle->address = addr;
    out_handle->length = length;
    out_handle->lkey = 0xDEADBEEF;
    out_handle->rkey = 0xCAFEBABE;
    return true;
}

uint64_t simulate_rdma_read(const RDMABufferHandle* handle) noexcept {
    if (!handle || !handle->address) return 0;
    
    uint64_t start = Platform::read_hardware_counter();
    // Volatile load to prevent compiler elimination
    volatile uint64_t* ptr = static_cast<volatile uint64_t*>(handle->address);
    uint64_t val = *ptr;
    (void)val;
    uint64_t end = Platform::read_hardware_counter();
    
    return (end > start) ? (end - start) : 0;
}

} // namespace Network
} // namespace NanoFence