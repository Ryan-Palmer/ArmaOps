# ArmaOps

Artillery fire-solution calculator for Arma, on .NET 10 (`ArmaOps/ArmaOps.sln`).

The maths and app logic are plain `net10.0` libraries. Only `ArmaOps/ArmaOps` (the `net10.0-android` app) depends on Android.

## Build

Needs the .NET 10 SDK and, for the app, the Android workload and an Android SDK.

    dotnet test ArmaOps/ArmaOps.Test

    dotnet workload install android
    dotnet build ArmaOps/ArmaOps/ArmaOps.Droid.csproj -t:InstallAndroidDependencies -p:AndroidSdkDirectory=<sdk path> -p:AcceptAndroidSDKLicenses=True
    dotnet build ArmaOps/ArmaOps/ArmaOps.Droid.csproj -p:AndroidSdkDirectory=<sdk path>
