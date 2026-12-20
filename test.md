# After establishing an ethernet connection

- ping the stm32Client from the Raspberry Pi:

```bash
ping -I eth0 -c 3 192.168.10.10               

PING 192.168.10.10 (192.168.10.10) from 192.168.10.20 eth0: 56(84) bytes of data.
64 bytes from 192.168.10.10: icmp_seq=1 ttl=255 time=0.431 ms
64 bytes from 192.168.10.10: icmp_seq=2 ttl=255 time=0.421 ms
64 bytes from 192.168.10.10: icmp_seq=3 ttl=255 time=0.413 ms

--- 192.168.10.10 ping statistics ---
3 packets transmitted, 3 received, 0% packet loss, time 2026ms
rtt min/avg/max/mdev = 0.413/0.421/0.431/0.007 ms
```

- displays the neighbour (ARP) table entries for the eth0 interface, which is the one we are using between the stm and the raspberry pi:

```bash
└─$ ip neigh show dev eth0         
192.168.10.10 lladdr 00:80:e1:00:00:00 STALE 
```

