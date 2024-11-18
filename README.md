<a name="readme-top"></a>

# Homework - Low level I/O in C

Purpose: 

To demonstrate one possible communication mechanism for devices and device drivers to use in the operating system.  While devices more commonly communicate over busses in the system, Memory Mapped I/O can also be used.
Resources:

Your Linux VirtualBox machine and this zip file

Download this zip file
Description of the provided code:

For this homework, you will be working with two processes that communicate using Memory Mapped I/O (MMIO).  MMIO gives the ability to share large amounts of data quickly within a system by mapping a portion of memory that is shared between multiple processes.  This memory is backed by a named file in the file system.  The file allows for reliable communications that can persist between instances of the processes.

I have written two programs that share a single shared memory location which contains an array of a message type.  Each process only writes to one of the array elements and only reads from the other.  Communication is synchronized by using system semaphores.  The semaphores are maintained in kernel memory and provide control indicating that data has been written or read from the shared memory.
What you must do:

There are currently three message types defined in the messages.h file.  I have implemented the code to send text message.   You will implement the code to:

    Send an array of up to 127 integers/floats.  Just ask for the number of integers to send, then read them in to the union field for the appropriate array, set the message type and the message size.
    When either a float or integer array has been received, the "msgsize" field of the "Msg" type should contain the number of elements in the array.  Average the array values and write a label for the value and print out the average of the integer/float array.

You only need to implement the integer or float array portion.  NOTE:  when reading a message, the type of message is checked to determine what code should be done, so make sure you fill in all three fields of the message, and set post the appropriate semaphore (data_ready for the "device" and cmd_ready for the "driver").
Turn-in:

Perform a "make clean" to remove the executable files and zip up the folder and submit the zip file.

NOTE: You must open two terminals in the folder where the files are.  One will run the "p" program and the other will run the "c" program.

 
Output from "p", the driver program:

wsu@sum24-1:~/hwmmio/onefile$ ./p


Please choose from the following options.

	1 - Send a text messaage
	2 - Send an array of integers
	3 - Send an array of floats
	4 - Read data from other process
	5 - Exit the program

		Choice? 4
	No data to read from device


Please choose from the following options.

	1 - Send a text messaage
	2 - Send an array of integers
	3 - Send an array of floats
	4 - Read data from other process
	5 - Exit the program

		Choice? 1
Enter msg to send:
	Hey, start doing some device stuff...


Please choose from the following options.

	1 - Send a text messaage
	2 - Send an array of integers
	3 - Send an array of floats
	4 - Read data from other process
	5 - Exit the program

		Choice? 4
The message received is:
Okay.  Give me a few minutes.


Please choose from the following options.

	1 - Send a text messaage
	2 - Send an array of integers
	3 - Send an array of floats
	4 - Read data from other process
	5 - Exit the program

		Choice? 1
Enter msg to send:
	Waiting ...


Please choose from the following options.

	1 - Send a text messaage
	2 - Send an array of integers
	3 - Send an array of floats
	4 - Read data from other process
	5 - Exit the program

		Choice? 4
The message received is:
You're still here? It's Friday, I'm going home... wait till Monday.


Please choose from the following options.

	1 - Send a text messaage
	2 - Send an array of integers
	3 - Send an array of floats
	4 - Read data from other process
	5 - Exit the program

		Choice? 5
Exiting program now
wsu@sum24-1:~/hwmmio/onefile$ 

 
Ouput from "c", the device program:

wsu@sum24-1:~/hwmmio/onefile$ ./c


Please choose from the following options.

	1 - Send a text messaage
	2 - Send an array of integers
	3 - Send an array of floats
	4 - Read data from other process
	5 - Exit the program

		Choice? 4
	No command for the device


Please choose from the following options.

	1 - Send a text messaage
	2 - Send an array of integers
	3 - Send an array of floats
	4 - Read data from other process
	5 - Exit the program

		Choice? 4
The message received is:
Hey, start doing some device stuff...


Please choose from the following options.

	1 - Send a text messaage
	2 - Send an array of integers
	3 - Send an array of floats
	4 - Read data from other process
	5 - Exit the program

		Choice? 1     
Enter msg to send:
	Okay.  Give me a few minutes.


Please choose from the following options.

	1 - Send a text messaage
	2 - Send an array of integers
	3 - Send an array of floats
	4 - Read data from other process
	5 - Exit the program

		Choice? 4
The message received is:
Waiting ...


Please choose from the following options.

	1 - Send a text messaage
	2 - Send an array of integers
	3 - Send an array of floats
	4 - Read data from other process
	5 - Exit the program

		Choice? 1  
Enter msg to send:
	You're still here? It's Friday, I'm going home... wait till Monday.


Please choose from the following options.

	1 - Send a text messaage
	2 - Send an array of integers
	3 - Send an array of floats
	4 - Read data from other process
	5 - Exit the program

		Choice? 5
Exiting program now
wsu@sum24-1:~/hwmmio/onefile$ 



--------------------------------------------------------------------------------------------------------------------------
== We're Using GitHub Under Protest ==

This project is currently hosted on GitHub.  This is not ideal; GitHub is a
proprietary, trade-secret system that is not Free and Open Souce Software
(FOSS).  We are deeply concerned about using a proprietary system like GitHub
to develop our FOSS project. I have a [website](https://bellKevin.me) where the
project contributors are actively discussing how we can move away from GitHub
in the long term.  We urge you to read about the [Give up GitHub](https://GiveUpGitHub.org) campaign 
from [the Software Freedom Conservancy](https://sfconservancy.org) to understand some of the reasons why GitHub is not 
a good place to host FOSS projects.

If you are a contributor who personally has already quit using GitHub, please
email me at **bellKevin@pm.me** for how to send us contributions without
using GitHub directly.

Any use of this project's code by GitHub Copilot, past or present, is done
without our permission.  We do not consent to GitHub's use of this project's
code in Copilot.

![Logo of the GiveUpGitHub campaign](https://sfconservancy.org/img/GiveUpGitHub.png)

<p align="right">(<a href="#readme-top">back to top</a>)</p>
