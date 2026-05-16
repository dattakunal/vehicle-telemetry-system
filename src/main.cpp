#include <iostream>
#include <thread>
#include <chrono>
#include "CANFrame.hpp"
#include "CanDecoder.hpp"
#include "ThreadSafeQueue.hpp"

ThreadSafeQueue<CANFrame> queue;

void producer(std::stop_token st)
{
    uint32_t counter = 0;

    while (!st.stop_requested())
    {
        // -------- Speed Frame --------
        {
            CANFrame frame;

            int speed = 60 + (counter % 40); // 60–99 km/h

            frame.id = 0x100;
            frame.dlc = 2;

            frame.data[0] = speed & 0xFF;
            frame.data[1] = (speed >> 8) & 0xFF;

            frame.timestamp = counter;

            queue.push(frame);

            std::cout
                << "Produced Speed: "
                << speed
                << " km/h\n";
        }

        // -------- RPM Frame --------
        {
            CANFrame frame;

            int rpm = 1000 + ((counter * 100) % 3000);

            frame.id = 0x200;
            frame.dlc = 2;

            frame.data[0] = rpm & 0xFF;
            frame.data[1] = (rpm >> 8) & 0xFF;

            frame.timestamp = counter;

            queue.push(frame);

            std::cout
                << "Produced RPM: "
                << rpm
                << '\n';
        }

        // -------- Temperature Frame --------
        {
            CANFrame frame;

            int temp = 80 + (counter % 15);

            frame.id = 0x300;
            frame.dlc = 1;

            frame.data[0] = temp;

            frame.timestamp = counter;

            queue.push(frame);

            std::cout
                << "Produced Temp: "
                << temp
                << " C\n";
        }

        ++counter;

        std::this_thread::sleep_for(
            std::chrono::milliseconds(500));
    }
}
void consumer()
{
    CanDecoder decoder;

    while (true)
    {
        auto frame = queue.wait_and_pop();

        if (!frame.has_value())
            break;

        decoder.decode(*frame);

        auto t = decoder.getTelemetry();

        std::cout
            << "Speed: " << t.speed
            << " RPM: " << t.rpm
            << " Temp: " << t.temperature
            << "\n";
    }
}

int main()
{
    std::jthread t1(producer);
    std::jthread t2(consumer);

    std::this_thread::sleep_for(std::chrono::seconds(5));

    std::cout << "Stopping system...\n";

    queue.close(); // IMPORTANT
    t1.request_stop();
    t2.request_stop();
}