#pragma once

// The value is a worker number encoded in a Windows TLS value, not an address.
void* fnvJobThread() noexcept;
void fnvSetJobThread(void* number) noexcept;
