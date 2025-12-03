// src/hello_publisher_listener.cxx
//
// VxWorks 23.03 RTP + RTI Connext DDS (Modern C++)
// HelloWorld publisher with DataWriterListener
//  - 기본 QoS 사용 (QoS XML 안 씀)
//  - shared_ptr 기반 listener 등록

#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>
#include <chrono>

#include <memory>

#include <dds/dds.hpp>
#include <rti/config/Logger.hpp>
#include "hello_world.hpp"

using HelloWorldType = HelloWorld;

// DataWriterListener 구현 (RTI listeners 예제 패턴)
class HelloWorldDataWriterListener
    : public dds::pub::NoOpDataWriterListener<HelloWorldType>
{
public:
    void on_publication_matched(
        dds::pub::DataWriter<HelloWorldType>&,
        const dds::core::status::PublicationMatchedStatus& status) override
    {
        std::cout << "[WriterListener] on_publication_matched: "
                  << "current_count_change=" << status.current_count_change()
                  << ", current_count=" << status.current_count()
                  << std::endl;
    }

    void on_offered_incompatible_qos(
        dds::pub::DataWriter<HelloWorldType>&,
        const dds::core::status::OfferedIncompatibleQosStatus& status) override
    {
        std::cout << "[WriterListener] on_offered_incompatible_qos: "
                  << "last_policy_id=" << status.last_policy_id()
                  << ", total_count=" << status.total_count()
                  << std::endl;
    }

    void on_liveliness_lost(
        dds::pub::DataWriter<HelloWorldType>&,
        const dds::core::status::LivelinessLostStatus& status) override
    {
        std::cout << "[WriterListener] on_liveliness_lost: "
                  << "total_count=" << status.total_count()
                  << ", total_count_change=" << status.total_count_change()
                  << std::endl;
    }
};

int main(int argc, char* argv[])
{
    int domain_id    = 0;
    int sample_count = 0;   // 0이면 무한 송신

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
    rti::config::Logger::instance().output_file("ddslog_pub_listener.txt");

    using namespace dds::domain;
    using namespace dds::topic;
    using namespace dds::pub;

    try {
        // 1) Participant (기본 QoS)
        DomainParticipant participant(domain_id);

        // 2) Topic
        Topic<HelloWorldType> topic(participant, "HelloWorldTopic");

        // 3) Publisher + Writer
        Publisher publisher(participant);
        DataWriter<HelloWorldType> writer(publisher, topic);

        // 4) WriterListener 생성 + shared_ptr 기반 등록
        auto writer_listener =
            std::make_shared<HelloWorldDataWriterListener>();

        dds::core::status::StatusMask mask =
            dds::core::status::StatusMask::publication_matched() |
            dds::core::status::StatusMask::offered_incompatible_qos() |
            dds::core::status::StatusMask::liveliness_lost();

        writer.set_listener(writer_listener, mask);

        // 5) 데이터 송신 (콜백은 RTI 내부 thread에서 호출)
        HelloWorldType data;
        int count = 0;

        while (sample_count == 0 || count < sample_count) {
            data.msg("Hello (listener) from VxWorks #" + std::to_string(count));

            std::cout << "[Publisher] write: "
                      << data.msg() << std::endl;

            writer.write(data);

            ++count;
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }

        std::cout << "Hello Publisher (listener) finished." << std::endl;
    }
    catch (const dds::core::Exception& ex) {
        std::cerr << "DDS exception in publisher listener sample: "
                  << ex.what() << std::endl;
        return -1;
    }
    catch (const std::exception& ex) {
        std::cerr << "std::exception in publisher listener sample: "
                  << ex.what() << std::endl;
        return -1;
    }

    return 0;
}
