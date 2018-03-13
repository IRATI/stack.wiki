modprobe 8021q
  
ip link add link eth0 name eth0.60 type vlan id 60
ip link set dev eth0.60 up
ip link add link eth0 name eth0.21 type vlan id 21
ip link set dev eth0.21 up
ifconfig eth0.21 192.168.1.60 netmask 255.255.255.0
service ssh start

modprobe rina-irati-core irati_verbosity=7 
modprobe shim-eth-vlan
modprobe rina-default-plugin
modprobe normal-ipcp
  
/usr/local/irati/bin/ipcm -c /usr/local/irati/etc/ipcm-berlin.conf -l DEBUG &> log &
