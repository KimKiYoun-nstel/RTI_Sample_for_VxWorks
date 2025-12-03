// src/hello_subscriber_listener.cxx
//
// VxWorks 23.03 RTP + RTI Connext DDS (Modern C++)
// HelloWorld subscriber with DataReaderListener
//  - 기본 QoS 사용 (QoS XML 안 씀)
//  - shared_ptr 기반 listener 등록
//  - 데이터 처리는 on_data_available()에서 진행

#include <cstdlib>
#include <iostream>
#include <thread>
#include <chrono>

#include <memory>

#include <dds/dds.hpp>
#include <rti/config/Logger.hpp>
#include "hello_world.hpp"

using HelloWorldType = HelloWorld;

// DataReaderListener 구현 (RTI listeners 예제 패턴)
class HelloWorldDataReaderListener
    : public dds::sub::NoOpDataReaderListener<HelloWorldType>
{
public:
    void on_data_available(
        dds::sub::DataReader<HelloWorldType>& reader) override
    {
        // Modern C++ API의 LoanedSamples 사용
        auto samples = reader.take();

        for (auto const& sample : samples) {
            if (sample.info().valid()) {
                std::cout << "[ReaderListener] Received: "
                          << sample.data().msg()
                          << std::endl;
            } else {
                std::cout << "[ReaderListener] Got metadata" << std::endl;
            }
        }
    }

    void on_subscription_matched(
        dds::sub::DataReader<HelloWorldType>&,
        const dds::core::status::SubscriptionMatchedStatus& status) override
    {
        std::cout << "[ReaderListener] on_subscription_matched: "
                  << "current_count_change=" << status.current_count_change()
                  << ", current_count=" << status.current_count()
                  << std::endl;
    }
};

int main(int argc, char* argv[])
{
    int domain_id    = 0;
    int sample_count = 0;   // 0이면 무한 대기

    if (argc >= 2) {
        domain_id = std::atoi(argv[1]);
    }
    if (argc >= 3) {
        sample_count = std::atoi(argv[2]);
    }

    // RTI 로그 설정 (파일 경로는 타겟 기준)
    rti::config::Logger::instance().verbosity(
        rti::config::Verbosity::STATUS_ALL);
    rti::config::Logger::instance().print_format_by_log_level(
        rti::config::PrintFormat::MAXIMAL,
        rti::config::LogLevel::STATUS_ALL);
    rti::config::Logger::instance().output_file("ddslog_sub_listener.txt");

    using namespace dds::domain;
    using namespace dds::topic;
    using namespace dds::sub;

    try {
        // 1) Participant (기본 QoS)
        DomainParticipant participant(domain_id);

        // 2) Topic
        Topic<HelloWorldType> topic(participant, "HelloWorldTopic");

        // 3) Subscriber + Reader
        Subscriber subscriber(participant);
        DataReader<HelloWorldType> reader(subscriber, topic);

        // 4) ReaderListener 생성 + shared_ptr 기반 등록
        auto reader_listener =
            std::make_shared<HelloWorldDataReaderListener>();

        dds::core::status::StatusMask mask =
            dds::core::status::StatusMask::data_available() |
            dds::core::status::StatusMask::subscription_matched();

        reader.set_listener(reader_listener, mask);

        // 5) main 스레드는 단순히 대기만
        //    실제 데이터 처리는 on_data_available() 콜백에서 함
        int count = 0;
        while (sample_count == 0 || count < sample_count) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            ++count;
        }

        std::cout << "Hello Subscriber (listener) finished." << std::endl;
    }
    catch (const dds::core::Exception& ex) {
        std::cerr << "DDS exception in subscriber listener sample: "
                  << ex.what() << std::endl;
        return -1;
    }
    catch (const std::exception& ex) {
        std::cerr << "std::exception in subscriber listener sample: "
                  << ex.what() << std::endl;
        return -1;
    }

    return 0;
}
