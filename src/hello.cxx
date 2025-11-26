#include <iostream>
#include <dds/dds.hpp>

int main(int argc, char* argv[])
{
    std::cout << "Creating DomainParticipant..." << std::endl;

    try {
        // 아무 QoS 프로파일 이름도 안 쓰고,
        // 그냥 기본 생성만 해 본다
        dds::domain::DomainParticipant participant(0);

        std::cout << "DomainParticipant created OK" << std::endl;
    }
    catch (const dds::core::Exception& ex) {
        std::cerr << "DDS exception: " << ex.what() << std::endl;
    }
    catch (const std::exception& ex) {
        std::cerr << "std::exception: " << ex.what() << std::endl;
    }

    std::cout << "End of main()" << std::endl;
    return 0;
}
