#include <mutex>
#include <vector>
#include <iostream>
#include <fstream>
#include <chrono>
#include <thread>
#include <semaphore>
#include <cstdlib>

static std::ofstream outfile("log.txt");

class Node{
    public:
        int value;
        Node* next;
};
/*No need to touch the above code */

// Lock-based Concurrent Queue (of strictly positive integers)
class ConcurrentQueue{
    Node* head;
    Node* tail;
    int size;
    std::counting_semaphore<INT_MAX> cons;
    std::counting_semaphore<INT_MAX> prod;

    std::mutex headMtx;
    std::mutex tailMtx;
    // You might need additional variables here

    public:
        ConcurrentQueue(int len): cons(0), size(len), prod(len){
            head = new Node();
            head->next = NULL;
            head->value = 0; //dummy node so we can have head and tail
            tail = head;
        }

        void printQueue(){
            Node* current = this->head;
            while (current != NULL)
            {
               std::cout << current->value  << " --> ";
               current = current->next;
            }
            std::cout << "NULL" << std::endl; 
        }
        

        // Enqueues input value at the tail of the list
        void enqueue(int value){
            // fill in and add the two lines below:
            // std::string s = "Enqueued " + std::to_string(value) + ". \n";
            // outfile << s;

            //std::cout << "Entered enqueue function" << std::e

            if (value <= 0){
                return;
            }

            Node* new_node = new Node();
            new_node->value = value;

            new_node->next = NULL;

            prod.acquire();

            tailMtx.lock();
            tail->next = new_node;
            tail = new_node;

            std::string s = "Enqueued " + std::to_string(value) + ". \n";
            outfile << s;

            tailMtx.unlock();
            cons.release();

        }
            //std::cout << "After Enqueue " << std::endl;
            //printQueue();

        // Dequeues value of head of the list, and outputs it
        // Should block if the list is empty
        int dequeue(){
            // fill in and add the two lines below, where returnValue is the output of the dequeue function:
            // std::string s = "Dequeued " + std::to_string(returnValue) + ". \n";
            // outfile << s;
            
            cons.acquire();

            headMtx.lock();

            Node* first = head->next;

            int returnValue = first->value;

            //so we can del
            Node* oldNode = head;
            //change up head
            head = first;

            std::string s = "Dequeued " + std::to_string(returnValue) + ". \n";
            outfile << s;

            headMtx.unlock();
            prod.release();
            delete oldNode;
            return returnValue;
        }

        // Dequeues value of head of the list, and outputs it
        // Non-blocking, if the list is empty it returns NULL
        int try_dequeue(){
            // fill in and add the two lines below if successful dequeue, where returnValue is the output of the dequeue function:
            // std::string s = "Successfully dequeued " + std::to_string(returnValue) + ". \n";
            // outfile << s;
            // Else add the two lines below if unsuccessful dequeue:
            // std::string s = "Failed dequeued. \n";
            // outfile << s;

            if(!cons.try_acquire()){
                std::string s = "Failed dequeued. \n";
                outfile << s;
                return NULL;
            }

            headMtx.lock();

            if (head->next == NULL){ //for empty list
                headMtx.unlock();
                std::string s = "Failed dequeued. \n";
                outfile << s;
                return NULL;      
            }

            Node* first_el = head->next;
            int returnValue = first_el->value;

            Node* oldNode = head;
            head = first_el;

            std::string s = "Successfully dequeued " + std::to_string(returnValue) + ". \n";
            outfile << s;

            headMtx.unlock();
            prod.release();
            delete oldNode;

            return returnValue;
        }

        // Looks (but does not remove) at value of head of the list, and outputs it
        // Should block if the list is empty
        int peek(){
            // fill in and add the two lines below, where returnValue is the head value (or value that stayed longest in the list):
            // std::string s = "Peeked " + std::to_string(returnValue) + ". \n";
            // outfile << s;

            cons.acquire();
            headMtx.lock();

            int returnValue = head->next->value; //firsts val

            std::string s = "Peeked " + std::to_string(returnValue) + ". \n";
            outfile << s;

            //not prod cuz we arent removing anything just peeking

            headMtx.unlock();
            cons.release();
            return returnValue;
        }

        // Looks (but does not remove) at value of head of the list, and outputs it
        // Non-blocking, if the list is empty it returns NULL
        int try_peek(){
            // fill in and add the two lines below if successful peek, where returnValue is the head value (or value that stayed longest in the list):
            // std::string s = "Successfully peeked " + std::to_string(returnValue) + ". \n";
            // outfile << s;
            // Else add the two lines below if unsuccessful peek:
            // std::string s = "Failed peek. \n";
            // outfile << s;

            headMtx.lock();
            if (head->next == NULL){
                std::string s = "Failed peek. \n";
                outfile << s;
                headMtx.unlock();
                return NULL;
            }
            int returnValue = head->next->value;
            std::string s = "Successfully peeked " + std::to_string(returnValue) + ". \n";
            outfile << s;
            headMtx.unlock();
            return returnValue;
        }
};


/*From this part onwards, code to test the concurrent queue */
void randomEnqueuer(ConcurrentQueue &l){
    std::srand(std::time(0));
    std::this_thread::sleep_for(std::chrono::milliseconds(rand()%1000)); 
    int queuedValue = rand() % 100+1;
    l.enqueue(queuedValue);
}

void randomDequeuer(ConcurrentQueue &l){
    std::srand(std::time(0));
    std::this_thread::sleep_for(std::chrono::milliseconds(rand()%1000)); 
    l.dequeue();
}

void randomPeek(ConcurrentQueue &l){
    std::srand(std::time(0));
    std::this_thread::sleep_for(std::chrono::milliseconds(rand()%1000)); 
    l.peek();
}

void randomTryDequeue(ConcurrentQueue &l){
    std::srand(std::time(0));
    std::this_thread::sleep_for(std::chrono::milliseconds(rand()%1000)); 
    l.try_dequeue();
}

void randomTryPeek(ConcurrentQueue &l){
    std::srand(std::time(0));
    std::this_thread::sleep_for(std::chrono::milliseconds(rand()%1000)); 
    l.try_peek();
}

int main(int argc, char *argv[]){

    int producerNumber = 14;
    int consumerNumber = 14;
    if (argc >= 2){
        producerNumber = std::strtol(argv[1], nullptr, 0);
        consumerNumber = std::strtol(argv[2], nullptr, 0);        
    }
    std::vector<std::thread> threads;
    ConcurrentQueue list(10);

    for (int i = 0;  i < producerNumber; i++){
        threads.push_back(std::thread(randomEnqueuer,std::ref(list)));
    }
    for (int i = 0;  i < consumerNumber; i++){
        threads.push_back(std::thread(randomDequeuer,std::ref(list)));
    }
    threads.push_back(std::thread(randomPeek,std::ref(list)));

    for (int i = 0; i < threads.size(); ++i){
        threads[i].join();
    }
    threads.push_back(std::thread(randomTryDequeue,std::ref(list)));
    threads.back().join();
    threads.push_back(std::thread(randomTryPeek,std::ref(list)));
    threads.back().join();

    outfile.close();

    return 0;
}