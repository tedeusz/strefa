#!/bin/sh
# Buduje android/build/Strefa.apk. Potrzebne: Android SDK (ANDROID_HOME: build-tools, platforms/android-34),
# NDK (ANDROID_NDK_LATEST_HOME albo ANDROID_NDK_HOME), javac, zip. Na GitHubie: .github/workflows/android.yml.
set -eu
cd "$(dirname "$0")/.."
SDK=${ANDROID_HOME:?ustaw ANDROID_HOME}
NDK=${ANDROID_NDK_LATEST_HOME:-${ANDROID_NDK_HOME:?ustaw ANDROID_NDK_HOME}}
BT=$(ls -d "$SDK"/build-tools/* | sort -V | tail -1)
JAR=$SDK/platforms/android-34/android.jar
[ -f "$JAR" ] || JAR=$(ls -d "$SDK"/platforms/android-*/android.jar | sort -V | tail -1)
CC=$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin/clang
GLUE=$NDK/sources/android/native_app_glue
OUT=android/build
NUMER=${NUMER:-1}
ABIS=${ABIS:-"arm64-v8a armeabi-v7a"}      # telefony; do emulatora: ABIS=x86_64
rm -rf "$OUT"
mkdir -p "$OUT/apk" "$OUT/classes"

for abi in $ABIS; do
    case $abi in
        arm64-v8a) cel=aarch64-linux-android24 ;;
        armeabi-v7a) cel=armv7a-linux-androideabi24 ;;
        x86_64) cel=x86_64-linux-android24 ;;
        *) echo "nieznane ABI: $abi"; exit 1 ;;
    esac
    mkdir -p "$OUT/apk/lib/$abi"
    echo "== $abi"
    "$CC" --target="$cel" -std=gnu11 -O2 -fPIC -shared -DSTREFA_ANDROID ${DODATKOWE:-} -I. -I"$GLUE" \
        -Wall -Wno-unused -Wno-missing-braces -Wno-implicit-const-int-float-conversion \
        strefa.c "$GLUE/android_native_app_glue.c" -o "$OUT/apk/lib/$abi/libstrefa.so" \
        -u ANativeActivity_onCreate -Wl,-Bsymbolic -Wl,--no-undefined -Wl,-z,max-page-size=16384 \
        -landroid -llog -lEGL -lGLESv1_CM -lOpenSLES -lm -s
done

echo "== java i zasoby"
javac -nowarn -source 1.8 -target 1.8 -classpath "$JAR" -d "$OUT/classes" android/java/StrefaActivity.java
"$BT/d8" --release --min-api 24 --lib "$JAR" --output "$OUT/apk" "$OUT"/classes/pl/tedeusz/strefa/*.class
"$BT/aapt2" compile --dir android/res -o "$OUT/res.zip"
"$BT/aapt2" link -o "$OUT/base.apk" -I "$JAR" --manifest android/AndroidManifest.xml "$OUT/res.zip" \
    --version-code "$NUMER" --replace-version --version-name 1.6
(cd "$OUT/apk" && zip -q -r -9 ../base.apk classes.dex lib)
"$BT/zipalign" -f -p 4 "$OUT/base.apk" "$OUT/aligned.apk"

# klucz testowy tworzony na nowo przy kazdym budowaniu (klucza nie trzymamy w publicznym repo),
# dlatego przed instalacja nowszej wersji trzeba odinstalowac stara
keytool -genkeypair -keystore "$OUT/test.keystore" -storepass android -keypass android -alias test \
    -keyalg RSA -keysize 2048 -validity 10000 -dname "CN=Strefa test" >/dev/null 2>&1
"$BT/apksigner" sign --ks "$OUT/test.keystore" --ks-pass pass:android --key-pass pass:android --out "$OUT/Strefa.apk" "$OUT/aligned.apk"
"$BT/apksigner" verify "$OUT/Strefa.apk"
ls -l "$OUT/Strefa.apk"
