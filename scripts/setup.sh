set -e

WINE_ROOT=~/.wine/drive_c
TOP=$(cd "$(dirname "$0")"; pwd)/..

echo "Making disc Directory"
mkdir $TOP/disc

download() {
	echo "Downloading $1..."
	wget -qP /tmp $1

	BASENAME=$(basename $1)

	#echo "moving files out of /tmp"
	#mv /tmp/$BASENAME $TOP
}

# download required files (registry + SDK package)
download "https://github.com/AngheloAlf/SN-Systems-ProDG_for_PS2_3.01/releases/latest/download/eegcc_2.95.3_sn_v1.36.tar.gz"

# apply environment variables from the registry file
# wine regedit prodg_env.reg

# Extract the compiler into the tools dir
mkdir $TOP/tools/cc
mkdir $TOP/tools/cc/eegcc-2.95.3-V1.36
echo "Extracting compiler to $TOP/tools..."
tar -xzf /tmp/eegcc_2.95.3_sn_v1.36.tar.gz -C $TOP/tools/cc/eegcc-2.95.3-V1.36

echo "Removing temporary files..."
rm "/tmp/eegcc_2.95.3_sn_v1.36.tar.gz"

# SN build 1.14, for the one library built with it (configure.py also fetches it if missing)
download "https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.95.3-114.tar.gz"
mkdir $TOP/tools/cc/eegcc-2.95.3-V1.14
tar -xzf /tmp/ee-gcc2.95.3-114.tar.gz -C $TOP/tools/cc/eegcc-2.95.3-V1.14
rm "/tmp/ee-gcc2.95.3-114.tar.gz"
