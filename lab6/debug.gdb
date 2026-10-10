set pagination off
set confirm off
break original.c:27
run < /tmp/lab6-input
print (long)(cmd-arg)
x/80bx arg
x/s cmd
quit
