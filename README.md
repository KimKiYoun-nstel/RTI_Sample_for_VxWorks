# dds_pubsub_vxworks

VxWorks 23.03 RTP + RTI Connext DDS 7.3.0 CTL 환경에서 동작하는
Modern C++ (C++11/14) HelloWorld Publish/Subscribe 예제입니다.

## 전제 환경

- WIND_BASE       = D:/WindRiver/vxworks/23.03
- NDDSHOME_CTL    = D:/WindRiver/workspace/rti_connext_dds-7.3.0
- WIND_CC_SYSROOT = D:/WindRiver/workspace/VxWorksProjects/t2080_VSB_SMP
- RTI_VX_LIB_DIR  = D:/WindRiver/workspace/rti_connext_dds-7.3.0/lib/ppce6500Vx23.03llvm15.0_rtp

## 빌드 방법

1. VxWorks 환경 진입

   ```bat
   "C:\WindRiver\wrenv.exe" -p vxworks-23.03
   ```

2. 환경 변수 설정

   ```bat
   set NDDSHOME_CTL=D:\WindRiver\workspace\rti_connext_dds-7.3.0
   set WIND_CC_SYSROOT=D:\WindRiver\workspace\VxWorksProjects\t2080_VSB_SMP
   cd D:\WindRiver\workspace\dds_pubsub_vxworks
   ```

3. IDL 타입 코드 생성 (최초 1회)

   ```bat
   make idl
   ```

4. 빌드

   ```bat
   make
   ```

   빌드 후 프로젝트 루트에 아래 파일이 생성됩니다.

   - `hello_publisher.vxe`
   - `hello_subscriber.vxe`
