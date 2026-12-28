#pragma once

namespace probare
{
    struct Version {
        static const char *major();
        static const char *minor();
        static const char *patch();

        static const char *version();
    };
} // namespace probare

#define PROBARE_VERSION ::probare::Version::version()

#define PROBARE_VERSION_MAJOR ::probare::Version::major()
#define PROBARE_VERSION_MINOR ::probare::Version::minor()
#define PROBARE_VERSION_PATCH ::probare::Version::patch()
