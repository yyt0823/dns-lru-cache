# DNS LRU Cache (Procedural)

A C++ implementation of a DNS resolver with an LRU (Least Recently Used) cache using the C++ standard library.

## Overview

This program simulates a DNS lookup system backed by a local `dns.txt` file. It maintains an in-memory LRU cache to speed up repeated lookups. When the cache is full, the least recently used entry is evicted to make room for new entries.

## Data Structures

- **`std::list<pair<string, string>>`** — doubly linked list storing `(domain, ip)` pairs in MRU-to-LRU order
- **`std::unordered_map<string, list::iterator>`** — hash map for O(1) lookups into the list

## Features

- `get_ip_address_from_file(domain)` — reads `dns.txt` and returns the IP for a domain
- `get_ip_address(domain)` — checks cache first, falls back to file, inserts into cache with LRU eviction
- `print_cache()` — prints current cache contents in order
- `print_dns_file(filename)` — prints the raw contents of a DNS file
- `clean_up_cache(filename)` — syncs cache with the DNS file (removes deleted entries, updates changed IPs)
- `add_update(filename)` — prompts user to add or update a domain/IP entry in both the file and cache

## DNS File Format

```
www.example.com=93.184.216.34
www.google.com=8.8.8.8
```

## Build & Run

```bash
g++ -o dns_lru assignment1.cpp
./dns_lru
```

## Cache Size

The cache holds a maximum of **5 entries** (defined by `CACHE_SIZE`).
