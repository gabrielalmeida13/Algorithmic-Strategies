#include <iostream>
#include <string>
#include <queue>

int main(){
    std::queue<int> q_processing;
    std::queue<int> q_arrive;
    int num_orders;
    std::cin >> num_orders;
    int processing_time = 0;
    for(int i = 0; i < num_orders; i++){
        int arrive_time, process_time;
        std::cin >> arrive_time >> process_time;
        q_arrive.push(arrive_time);
        q_processing.push(process_time);
    }
    while(!q_arrive.empty()){
        if(processing_time < q_arrive.front()){
            processing_time = q_arrive.front();
        }
        processing_time += q_processing.front();
        q_arrive.pop();
        q_processing.pop();
    }

    std::cout << processing_time << std::endl;
}