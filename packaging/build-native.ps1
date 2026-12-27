param(
	[ValidateSet('Debug', 'Release')]
	[string]$Configuration = 'Release',
	[switch]$StaticOnly
)

$ErrorActionPreference = 'Stop'
$projectRoot = Split-Path -Parent $PSScriptRoot
$configurationLower = $Configuration.ToLowerInvariant()
$buildDir = Join-Path $projectRoot "out/build/package-$configurationLower"
$installDir = Join-Path $projectRoot "out/install/$configurationLower"

$shared = if ($StaticOnly) { 'OFF' } else { 'ON' }

cmake -S $projectRoot -B $buildDir -G Ninja `
	"-DCMAKE_BUILD_TYPE=$Configuration" `
	-DPOSTANVIL_BUILD_STATIC=ON `
	"-DPOSTANVIL_BUILD_SHARED=$shared" `
	-DPOSTANVIL_BUILD_TESTS=OFF `
	"-DCMAKE_INSTALL_PREFIX=$installDir"
if ($LASTEXITCODE -ne 0) { throw "CMake configure failed ($LASTEXITCODE)" }
cmake --build $buildDir --parallel
if ($LASTEXITCODE -ne 0) { throw "CMake build failed ($LASTEXITCODE)" }
cmake --install $buildDir
if ($LASTEXITCODE -ne 0) { throw "CMake install failed ($LASTEXITCODE)" }
cmake --build $buildDir --target package
if ($LASTEXITCODE -ne 0) { throw "CMake package failed ($LASTEXITCODE)" }
