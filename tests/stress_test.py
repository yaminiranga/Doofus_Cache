
#  stress_test.py
# Created by Yamini Ranga on 08/06/26.


import threading
import requests
import time

URL_SET = "http://localhost:18080/set"
URL_GET = "http://localhost:18080/get/"
NUM_REQUESTS = 500  # Total operations per thread

def writer_worker(thread_id):
    """Spams POST requests to write data"""
    for i in range(NUM_REQUESTS):
        payload = {"key": f"key_{thread_id}_{i}", "value": f"value_{thread_id}_{i}"}
        try:
            requests.post(URL_SET, json=payload, timeout=1)
        except Exception:
            pass

def reader_worker(thread_id):
    """Spams GET requests to read data"""
    for i in range(NUM_REQUESTS):
        # Read keys that we know are being written
        key = f"key_{thread_id}_{i}"
        try:
            requests.get(URL_GET + key, timeout=1)
        except Exception:
            pass

if __name__ == "__main__":
    print("\n Booting up concurrent threads against DoofusCache Server...")
    
    threads = []
    start_time = time.time()

    # Launch 10 simultaneous Writer threads and 10 Reader threads (20 total parallel connections)
    for t_id in range(10):
        t_write = threading.Thread(target=writer_worker, args=(t_id,))
        t_read = threading.Thread(target=reader_worker, args=(t_id,))
        threads.extend([t_write, t_read])
        t_write.start()
        t_read.start()

    # Wait for all network workers to finish
    for t in threads:
        t.join()

    duration = (time.time() - start_time) * 1000
    print(f"\n STRESS TEST FINISHED!")
    print(f"\n Total Time elapsed: {duration:.2f} ms")
