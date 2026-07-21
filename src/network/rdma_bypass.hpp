#ifndef NANOFENCE_NETWORK_RDMA_BYPASS_HPP
#define NANOFENCE_NETWORK_RDMA_BYPASS_HPP

#include <cstddef>
#include <cstdint>

namespace NanoFence {
namespace Network {

    struct RDMABufferHandle {
        void* address;
        size_t length;
        uint32_t lkey;
        uint32_t rkey;
    };

    // Initializes kernel-bypass network buffer registration mock
    bool register_user_space_buffer(void* addr, size_t length, RDMABufferHandle* out_handle) noexcept;
    
    // Simulates an RDMA Read execution loop over direct memory
    uint64_t simulate_rdma_read(const RDMABufferHandle* handle) noexcept;

} // namespace Network
} // namespace NanoFence

#endif // NANOFENCE_NETWORK_RDMA_BYPASS_HPP