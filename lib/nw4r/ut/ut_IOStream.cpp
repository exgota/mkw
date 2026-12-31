#include "ut_IOStream.hpp"

namespace nw4r {
namespace ut {

bool IOStream::ReadAsync(void*, u32, AsyncFunctor, void*) { return false; }

s32 IOStream::Write(const void*, u32) { return 0; }

bool IOStream::WriteAsync(const void*, u32, AsyncFunctor, void*) { return false; }

bool IOStream::IsBusy() const { return false; }

detail::RuntimeTypeInfo IOStream::typeInfo(NULL);

} // namespace ut
} // namespace nw4r
