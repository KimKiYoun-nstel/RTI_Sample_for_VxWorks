// src/hello_subscriber.cxx
//
// VxWorks 23.03 RTP + RTI Connext DDS 7.3.0 CTL (Modern C++, C++11/14)

#include <cstdlib>
#include <iostream>
#include <vector>
#include <thread>
#include <chrono>

#include <dds/dds.hpp>
#include "hello_world.hpp"

int main(int argc, char *argv[])
{
    int domain_id    = 0;
    int sample_count = 0; // 0 이면 무한 루프

    if (argc >= 2) {
        domain_id = std::atoi(argv[1]);
    }
    if (argc >= 3) {
        sample_count = std::atoi(argv[2]);
    }

    using namespace dds::domain;
    using namespace dds::topic;
    using namespace dds::sub;

    try {
        // 1) 외부 QoS XML 로드
        dds::core::QosProvider qos_provider("qos_profiles.xml");

        // 2) Participant QoS 를 외부 프로파일에서 가져옴
        auto participant_qos =
            qos_provider.participant_qos("TriadQosLib::DefaultReliable");

        DomainParticipant participant(domain_id, participant_qos);

        // 3) Topic 생성
        Topic<HelloWorld> topic(participant, "HelloWorldTopic");

        // 4) Subscriber 생성 (기본 QoS)
        Subscriber subscriber(participant);

        // 5) DataReader QoS 를 외부 프로파일에서 가져옴
        auto reader_qos =
            qos_provider.datareader_qos("TriadQosLib::DefaultReliable");

        dds::sub::DataReader<HelloWorld> reader(subscriber, topic, reader_qos);

        int received = 0;

        while (sample_count == 0 || received < sample_count) {
            std::vector<dds::sub::Sample<HelloWorld>> samples;

            reader.take(std::back_inserter(samples));

            for (auto &sample : samples) {
                if (sample.info().valid()) {
                    std::cout << "Received: "
                              << sample.data().msg() << std::endl;
                    ++received;
                }
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
    catch (const dds::core::Exception& ex) {
        std::cerr << "DDS exception in subscriber: "
                  << ex.what() << std::endl;
        return -1;
    }
    catch (const std::exception& ex) {
        std::cerr << "std::exception in subscriber: "
                  << ex.what() << std::endl;
        return -1;
    }

    return 0;
}
