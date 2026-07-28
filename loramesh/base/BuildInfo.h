namespace LoRaMesh
{

struct BuildInfo
{
    Version sdkVersion;

    Version firmwareVersion;

    const char* gitCommit;

    const char* buildDate;

    const char* buildTime;

    const char* compiler;

    const char* target;

    bool debugBuild;

    const char* projectName;

    const char* board;

    const char* buildType;

    const char* buildUser;

    const char* buildHost;

    const char* sdkName;
    
};

}