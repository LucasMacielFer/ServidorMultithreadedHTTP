#include "protocol/protoHTTP.h"

namespace protoHTTP
{
    class Parser
    {
    private:
        Parser* pInstance;

        Parser();
        ~Parser();

    public:
        static Parser* getInstance();
    }
}