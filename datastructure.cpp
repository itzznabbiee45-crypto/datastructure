#include <iostream>
#include <queue>
#include <thread>
#include <mutex>
#include <chrono>
using namespace std;
queue<int> q;
mutex m;
const int MAX_SIZE = 5;
void sender() {
 for(int packet = 1; packet <= 15; packet++) {
 this_thread::sleep_for(chrono::milliseconds(200));
 m.lock();
 if(q.size() == MAX_SIZE) {
 cout << "Sender: Queue Full! Congestion Occurred!" << endl;
 } else {
 q.push(packet);
 cout << "Sender: Sent Packet " << packet << endl
 m.unlock();
 }
}
void receiver() {
 while(true) {
 this_thread::sleep_for(chrono::milliseconds(500));
 m.lock();
 if(!q.empty()) {
 int pkt = q.front();
 q.pop();
 cout << "Receiver: Processed Packet " << pkt << endl;
 if(pkt == 15) {
 m.unlock();
 break;
 }
 }
 m.unlock();
 }
}
int main() {
 thread t1(sender);
 thread t2(receiver);
 t1.join();
 t2.join();
 return 0;
}
