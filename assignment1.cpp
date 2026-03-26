#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <list>
#include <unordered_map>

using namespace std;

//for LRU, make doubly linked list for easy access first and last
list<pair<string, string>> cacheList;
//augmented unordered_map
unordered_map<string, list<pair<string, string>>::iterator> dnsMap;

const int CACHE_SIZE = 5;

//Q1 read from txt, safety check and return value
string get_ip_address_from_file (const string& domain_name) {
    ifstream dnsFile("dns.txt");  
    if (!dnsFile.is_open()) {  
        return "";
    }
    
    string line;
    while (getline(dnsFile, line)) {
        stringstream ss(line);
        string key, value;

        if (getline(ss, key, '=') && getline(ss, value)) {  
            if (key == domain_name) { 
                dnsFile.close();
                return value;  
            }
        }
    }
    dnsFile.close(); 
    return ""; 
}
//helper function for Q2 Q4 with some help of chat gpt like auto it 'never seen a type auto in anyother language'
void update_lru(const string& domain_name) {
    auto it = dnsMap[domain_name];
    cacheList.splice(cacheList.begin(), cacheList, it);
}

//evict if exceed max size
void evict_lru() {
    if (cacheList.size() > CACHE_SIZE) {
        auto lru = cacheList.back();  
        dnsMap.erase(lru.first);        
        cacheList.pop_back();         
    }
}


//Q2 second version, added update, push_front and evict for precedence maintaining
string get_ip_address (const string& domain_name) {
    if (dnsMap.find(domain_name) != dnsMap.end()) {
        update_lru(domain_name);
        return dnsMap[domain_name]->second;
    }
    string ip_address = get_ip_address_from_file(domain_name);
    if (!ip_address.empty()) {
        cacheList.push_front({domain_name, ip_address});
        dnsMap[domain_name] = cacheList.begin();
        evict_lru();

    }

    return ip_address;
}

//Q3 print functions for cache
void print_cache(void) {
    cout << "\n---- CACHE ----\n";
    if (cacheList.empty()) {
        cout << "(Cache is empty)\n";
    } else {
        for (const auto& pair : cacheList) {
            cout << pair.first << " -> " << pair.second << endl;
        }
    }
    cout << "-----------------------\n";
}

//Q3 print functions for dns file
void print_dns_file(string filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "No file opened "  << endl;
        return;
    }

    cout << "\n---- DNS FILE (" << filename << ") ----\n";
    string line;
    while (getline(file, line)) {
        cout << line << endl;
    }
    cout << "--------------------------------------\n";
    file.close();
}


//Q5 read current file, remove and update
void clean_up_cache(string filename) {
    unordered_map<string, string> fileDns;
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open file: " << filename << endl;
        return;
    }
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string key, value;
        if (getline(ss, key, '=') && getline(ss, value)) {
            fileDns[key] = value;
        }
    }
    file.close();
    // Iterate over cacheList and remove or update entries.
    for (auto it = cacheList.begin(); it != cacheList.end(); ) {
        const string& domain = it->first;
        if (fileDns.find(domain) == fileDns.end()) {
            dnsMap.erase(domain);
            it = cacheList.erase(it);
        } else {
            if (it->second != fileDns[domain]) {
                it->second = fileDns[domain];
            }
            ++it;
        }
    }
}

//Q6 prompt check and update or add new entry
void add_update(string filename) {
    string domain, ip;
    cout << "\nEnter domain name: ";
    getline(cin, domain);
    cout << "Enter IP address: ";
    getline(cin, ip);

    unordered_map<string, string> fileDns;
    ifstream fileIn(filename);
    if (fileIn.is_open()) {
        string line;
        while (getline(fileIn, line)) {
            stringstream ss(line);
            string key, value;
            if (getline(ss, key, '=') && getline(ss, value)) {
                fileDns[key] = value;
            }
        }
        fileIn.close();
    }
    // Update or add the record.
    fileDns[domain] = ip;

    //write back to dns file
    ofstream fileOut(filename, ios::trunc);
    if (!fileOut.is_open()) {
        cout << "Error: Could not open file: " << filename << " for writing." << endl;
        return;
    }
    for (const auto& entry : fileDns) {
        fileOut << entry.first << "=" << entry.second << endl;
    }
    fileOut.close();

    if (dnsMap.find(domain) != dnsMap.end()) {
        dnsMap[domain]->second = ip;
        update_lru(domain);
    }
}




















int main() {
    // Fill the cache to its maximum capacity
    std::cout << "IP address for www.example.com: " << get_ip_address("www.example.com") << std::endl;
    std::cout << "IP address for www.google.com: " << get_ip_address("www.google.com") << std::endl;
    std::cout << "IP address for www.github.com: " << get_ip_address("www.github.com") << std::endl;
    std::cout << "IP address for www.stackoverflow.com: " << get_ip_address("www.stackoverflow.com") << std::endl;
    std::cout << "IP address for www.reddit.com: " << get_ip_address("www.reddit.com") << std::endl;
    
    // Print the cache contents
    print_cache();
    
    // Access an existing entry to update its position in the LRU list
    std::cout << "IP address for www.google.com: " << get_ip_address("www.google.com") << std::endl;
    
    // Add a new entry, which should evict the least recently used entry
    std::cout << "IP address for www.twitter.com: " << get_ip_address("www.twitter.com") << std::endl;
    
    // Print the cache contents again to verify the eviction
    print_cache();
    
    // Modify the DNS file to simulate changes
    std::ofstream dnsFile("dns.txt", std::ios::trunc);
    dnsFile << "www.example.com=192.168.1.101" << std::endl;
    dnsFile << "www.google.com=8.8.8.8" << std::endl;
    dnsFile << "www.github.com=192.30.255.113" << std::endl;
    dnsFile << "www.stackoverflow.com=151.101.1.69" << std::endl;
    dnsFile << "www.reddit.com=151.101.1.70" << std::endl;
    dnsFile.close();
    
    // Clean up the cache
    clean_up_cache("dns.txt");
    
    // Print the cache contents again to verify the cleanup
    print_cache();
    
    // Print the contents of the DNS file
    print_dns_file("dns.txt");
    
    // Test the add_update function
    add_update("dns.txt");
    
    // Print the cache and DNS file contents again to verify the changes
    print_cache();
    print_dns_file("dns.txt");
    
    return 0;
}
