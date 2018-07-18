ip link add link eth0 name eth0.10 type vlan id 10
ip link set dev eth0.10 up
ifconfig eth0.10 192.168.1.1 netmask 255.255.255.0
ifconfig eth0 10.10.90.1 netmask 255.255.255.0

modprobe rina-irati-core irati_verbosity=7
modprobe rina-default-plugin
modprobe normal-ipcp
modprobe shim-eth-vlan
systemctl stop NetworkManager.service
