#pragma once

#define LORAMESH_FORCE_INLINE inline
#define LORAMESH_NODISCARD [[nodiscard]]
#define LORAMESH_UNUSED(x) static_cast<void>(x)
#define LORAMESH_LIKELY(x) (x)
#define LORAMESH_UNLIKELY(x) (x)
