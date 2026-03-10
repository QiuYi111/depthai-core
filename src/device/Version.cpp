#include <depthai/device/Version.hpp>
#include <semver.hpp>

namespace dai {

/*
semver::prerelease convertPreReleaseToSemver(Version::PreReleaseType type) {
    switch(type) {
        case Version::PreReleaseType::ALPHA:
            return semver::prerelease::alpha;
        case Version::PreReleaseType::BETA:
            return semver::prerelease::beta;
        case Version::PreReleaseType::RC:
            return semver::prerelease::rc;
        case Version::PreReleaseType::NONE:
            return semver::prerelease::none;
        default:
            throw std::invalid_argument("Invalid pre-release type");
    }
}
*/

class Version::Impl {
   public:
    explicit Impl(const std::string& v) {
        auto posBuild = v.find('+');

        if(posBuild != std::string::npos) {
            buildInfo = v.substr(posBuild + 1);
        }

        auto semverStr = v.substr(0, posBuild);

        if(semverStr.empty() || !semver::valid(semverStr)) {
            throw std::invalid_argument("Invalid version string");
        }

        semver::parse(semverStr, version);
    }

    Impl(unsigned major,
         unsigned minor,
         unsigned patch,
         const PreReleaseType& type,
         const std::optional<uint16_t>& preReleaseVersion,
         const std::string& buildInfo)
        : buildInfo(buildInfo) {
        std::string v = std::to_string(major) + "." + std::to_string(minor) + "." + std::to_string(patch);
        if(type != PreReleaseType::NONE) {
            v += "-";
            switch(type) {
                case PreReleaseType::ALPHA: v += "alpha"; break;
                case PreReleaseType::BETA: v += "beta"; break;
                case PreReleaseType::RC: v += "rc"; break;
                case PreReleaseType::NONE: break;
                default: break;
            }
            if(preReleaseVersion) {
                v += "." + std::to_string(*preReleaseVersion);
            }
        }
        if(!semver::parse(v, version)) {
            throw std::invalid_argument("Invalid version combination: " + v);
        }
    }

    bool operator==(const Impl& other) const {
        return version == other.version;
    }

    bool operator<(const Impl& other) const {
        return version < other.version;
    }

    std::string toString() const {
        std::string result = version.to_string();
        if(!buildInfo.empty()) {
            result += "+" + buildInfo;
        }
        return result;
    }

    std::string toStringSemver() const {
        return version.to_string();
    }

    std::string getBuildInfo() const {
        return buildInfo;
    }

   private:
    semver::version<int, int, int> version;
    std::string buildInfo;
};

// Definitions of Version member functions
Version::Version(const std::string& v) : pimpl(spimpl::make_impl<Impl>(v)) {}

Version::Version(
    unsigned major, unsigned minor, unsigned patch, const PreReleaseType& type, const std::optional<uint16_t>& preReleaseVersion, const std::string& buildInfo)
    : pimpl(spimpl::make_impl<Impl>(major, minor, patch, type, preReleaseVersion, buildInfo)) {}

bool Version::operator==(const Version& other) const {
    return *pimpl == *other.pimpl;
}

bool Version::operator<(const Version& other) const {
    return *pimpl < *other.pimpl;
}

std::string Version::toString() const {
    return pimpl->toString();
}

std::string Version::toStringSemver() const {
    return pimpl->toStringSemver();
}

std::string Version::getBuildInfo() const {
    return pimpl->getBuildInfo();
}

}  // namespace dai