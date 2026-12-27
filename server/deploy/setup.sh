#!/bin/sh
# Installs the Halo 3 online server on a fresh Ubuntu 24.04 machine (e.g. an Oracle Cloud "Always Free" instance).
# Run from the folder that holds server.js and title_storage/:   sudo [MONTHLY_MB=800] sh deploy/setup.sh [domain]
# MONTHLY_MB caps the outgoing data a month (for hosts whose free tier counts it, like Google Cloud's 1 GB).
# Without a domain it uses <public-ip>.sslip.io, a free name that always points at that address.
set -eu

HERE=$(cd "$(dirname "$0")/.." && pwd)
[ "$(id -u)" = 0 ] || { echo "run with sudo"; exit 1; }
[ -f "$HERE/server.js" ] || { echo "server.js not found in $HERE"; exit 1; }
[ -d "$HERE/title_storage/default_hoppers" ] || { echo "title_storage/default_hoppers not found in $HERE"; exit 1; }

PUBLIC_IP=$(curl -4 -fsS https://api.ipify.org)
DOMAIN=${1:-$(echo "$PUBLIC_IP" | tr . -).sslip.io}
echo "public address $PUBLIC_IP, name $DOMAIN"

apt-get update -q
DEBIAN_FRONTEND=noninteractive apt-get install -y -q nodejs caddy iptables-persistent

# the server, under its own account
id halo3 >/dev/null 2>&1 || useradd --system --home /opt/halo3-server --shell /usr/sbin/nologin halo3
mkdir -p /opt/halo3-server/data
cp "$HERE/server.js" /opt/halo3-server/
cp "$HERE/bot-league.js" /opt/halo3-server/
rm -rf /opt/halo3-server/title_storage
cp -r "$HERE/title_storage" /opt/halo3-server/
chown -R halo3:halo3 /opt/halo3-server

cat > /etc/systemd/system/halo3-server.service <<EOF
[Unit]
Description=Halo 3 online server
After=network-online.target
Wants=network-online.target

[Service]
User=halo3
WorkingDirectory=/opt/halo3-server
Environment=PUBLIC_IP=$PUBLIC_IP
Environment=DATA_DIR=/opt/halo3-server/data
Environment=STORAGE_DIR=/opt/halo3-server/title_storage
Environment=MONTHLY_MB=${MONTHLY_MB:-0}
ExecStart=/usr/bin/node /opt/halo3-server/server.js
Restart=always
RestartSec=2
NoNewPrivileges=true
ProtectSystem=strict
ReadWritePaths=/opt/halo3-server/data

[Install]
WantedBy=multi-user.target
EOF

# HTTPS in front of the API (Caddy gets and renews a free Let's Encrypt certificate by itself)
cat > /etc/caddy/Caddyfile <<EOF
$DOMAIN {
	reverse_proxy 127.0.0.1:8080
}
EOF

# Oracle's Ubuntu images refuse everything but SSH in the machine's own firewall: open the game's ports
for rule in "tcp 80" "tcp 443" "tcp 8000" "udp 3075"; do
    set -- $rule
    iptables -C INPUT -p "$1" --dport "$2" -j ACCEPT 2>/dev/null && continue
    # before the catch-all REJECT, wherever it is
    at=$(iptables -L INPUT --line-numbers -n | awk '$2 == "REJECT" { print $1; exit }')
    if [ -n "$at" ]; then
        iptables -I INPUT "$at" -p "$1" --dport "$2" -j ACCEPT
    else
        iptables -A INPUT -p "$1" --dport "$2" -j ACCEPT
    fi
done
netfilter-persistent save

systemctl daemon-reload
systemctl enable --now halo3-server
systemctl restart halo3-server caddy

echo
echo "Done. Players set their Live server to:  https://$DOMAIN"
echo "Check it:  curl https://$DOMAIN/status"
