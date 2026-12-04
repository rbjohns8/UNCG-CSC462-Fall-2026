import threading
import sys
import time
import os

counter = 10
done = False
mutex = threading.Lock()

def inputloop():
    global counter
    global done
    
    for line in sys.stdin:
        with mutex:
            counter = counter + 2;
            
    done = True;

score = 0;

t = threading.Thread(target=inputloop)
t.start()

print('''
This is a silly game. Your score depends on how long you can keep the
numbers from getting to zero by pressing Enter. (Holding it down is
cheating!)
      ''')

while not done:
    with mutex:
        counter = counter - 1
    score = score + 1
    
    print("counter is: ", counter)
    
    time.sleep(.1)
    
    if counter <= 0:
        done = True;
        
print("score: ", score)

# os._exit(0) kills the entire process. It's not elegant, but better
# ways to kill a thread that has made a blocking system call involve
# getting deeper into Python Thread objects than I want to.
os._exit(0)
