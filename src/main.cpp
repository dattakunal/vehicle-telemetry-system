#include <iostream>
#include <thread>
#include <chrono>
#include "CANFrame.hpp"
#include "ThreadSafeQueue.hpp"

ThreadSafeQueue<CANFrame> queue;

void producer(std::stop_token st)
{
    uint32_t counter = 0;

    while (!st.stop_requested())
    {
        CANFrame frame;
        frame.id = 0x100 + (counter % 5);
        frame.dlc = 2;
        frame.data[0] = counter;
        frame.data[1] = counter + 1;
        frame.timestamp = counter;

        queue.push(frame);

        std::cout << "Produced: " << frame.id << "\n";

        ++counter;

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}

void consumer(std::stop_token st)
{
    while (!st.stop_requested())
    {
        auto frame = queue.wait_and_pop();

        if (!frame.has_value())
            break;

        std::cout << "Consumed: " << frame->id << "\n";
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