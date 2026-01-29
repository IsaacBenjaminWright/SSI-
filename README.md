I have implemented a basic SSI, which has the following features:

Basic Functions:

My submission can be successfully compiled by make without errors.
My ssi can be executed without additional parameters
shows a prompt waiting for user input, and the prompt is in the correct username@hostname: /home/user > format.
My ssi can exit cleanly


Foreground Execution:

it can execute commands without additional parameters, such as ls, pwd, date and output the content correctly.
it can execute commands with parameters, such as ls -alh, ls -alh ./, uname -a, ps -a
it can execute long-running programs in the foreground, and it can respond to Ctrl-C to stop the program. For example, ping 1.1.1.1, then Ctrl-C to stop it.
it can execute arbitrary external programs, and prints <name>: No such file or directory when the requested external program doesn't exist.


Changing Directories:

it can print the current working directory by pwd.
it can change to directories by specifying absolute directory paths, such as cd /usr/bin, cd /tmp.
My ssi can handle relative directory paths
My ssi can change to the user's home directory if no parameters are given to the cd command
The command prompt always prints the current working directory correctly.


Background Execution:

It can use bg to execute programs in the background, such as bg ping -c 5 1.1.1.1.
When putting a job into the background using bg, my ssi can still accept user input in the foreground.
can use bglist to list the currently running background jobs.
When a background job is finished, outputs <pid>: <program> <parameters> has terminated.