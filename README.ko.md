# 소개영상

[![Video Label](http://img.youtube.com/vi/LeH1Bvwoasw/0.jpg)](https://youtu.be/LeH1Bvwoasw)

---

# TEM-Geant4-1

한국어 | [English](README.md)

Geant4로 구현한 5렌즈 투과전자현미경(TEM) 모델입니다. 유효 초점거리로 각 렌즈 보어에 적용할 Gaussian 자기장을 계산하고, 점선원에서 실리콘 검출기까지 전자 궤적을 추적합니다. </br>
13th International Geant4 Tutorial in Korea 2026 (November 30, 2026 - December 4, 2026) 에서 제공되었던 예제파일(eaxmplekorea)을 기반으로 수정하였습니다. (기반 코드: https://github.com/asytov00/examplekorea)
</br>
</br>
<b>현재 버전 v 1.0.00</b>

---

## 컬럼 개념도

![TEM 컬럼의 측면 개념도. 화살표는 점선원에서 출발한 전자선이 렌즈 다섯 개와 텅스텐 타깃 위치를 지나 실리콘 검출기로 진행하는 방향을 나타낸다.](docs/tem-column.png)

*빔의 외곽은 `Lens2`에서 `Lens3`까지 좁아지고, 좁은 폭을 유지하며 타깃을 지난 뒤 `Lens4`에서 `Lens5`까지 넓어집니다.*

---

## 실제 모델링
<details>
<summary>펼쳐보기</summary>

<img src="docs/beam_line-2.png"  alt="GUI 내 TEM 모델 1"> 

- Geant4 GUI 내 표시 모델링

<img src="docs/beam_line-3.png"  alt="GUI 내 TEM 모델 2"> 

- "F" target 시점에서의 렌즈4, 렌즈5,감지기

<img src="docs/beam_line-4.png"  alt="GUI 내 TEM 모델 3"> 

- 전자선원(노란색) 시점에서의 렌즈 배열
  
</details>

---


## 시뮬레이션 결과 예시

<details>
<summary>기존 F 타깃 결과 펼쳐보기</summary>

<img src="docs/coordinate_shape.png"  alt="F 모양 좌표 모음"> 

- "F" target형상 폴리곤 

<img src="docs/beam_line-1.png"  alt="F형상 조사 결과 측면"> 

- "F" target에 대한 e-beam 4000 조사 결과 (측면)

<img src="docs/beam_F-1.png"  alt="F형상 조사 결과"> 

- "F" target에 대한 e-beam 4000 조사 결과

<img src="docs/beam_F-2.png"  alt="F형상 조사 결과 중 F형태 표시"> 

- "F" target에 대한 e-beam 4000 조사 결과 (F 형상 표시)

<img src="docs/beam_F-3.png"  alt="F 형상 조사의 감지기 에너지 맵핑"> 

- "F" target에 대한 detector에서의 감지 결과과 이미지파일핑

</details>

---


<details>
<summary>물질 패터닝된 타겟 예시</summary>
<img src="docs/speaki-3.png" alt="Original Pattern image">

- 패턴이미지 - 1

<img src="docs/speaki_detector.png" alt="Detection image">

- "패턴이미지 - 1"이 감지기에 투영된 형상


<img src="docs/pump-1.png" alt="Original Pattern image">

- 패턴이미지 - 2

<img src="docs/pump_detector.png" alt="Original Pattern image">

- "패턴이미지 - 2"가 감지기에 투영된 형상
</details>



---

전자는 광축 위의 점선원에서 출발해 음의 `z` 방향으로 진행합니다. 기본 선원은 200 keV 전자를 반각 2.43°의 원뿔 안에서 입체각에 대해 균일하게 방출합니다. 타깃의 설계 조명 반경은 23 mm이고, 투영부의 설계 배율은 8배입니다. [Geant4 General Particle Source](https://geant4.web.cern.ch/documentation/dev/bfad_html/ForApplicationDevelopers/GettingStarted/generalParticleSource.html)

| 렌즈 | 역할 | 유효 초점거리 (mm) | Gaussian 폭 σ (mm) | 피크 자장 B₀ (mT, 근삿값) |
| --- | --- | ---: | ---: | ---: |
| `Lens1` | 점선원의 원뿔 빔을 평행하게 시준 | 1200 | 100 | 7.276 |
| `Lens2` | 평행 빔을 수렴시킴 | 1550 | 80 | 7.110 |
| `Lens3` | 좁아진 빔을 타깃 앞에서 시준 | 700 | 360 | 5.693 |
| `Lens4` | 타깃을 지난 빔을 `Lens5` 방향으로 확장 | 650 | 95 | 10.287 |
| `Lens5` | 확장된 빔을 시준하고 검출면에 상을 맺음 | 5200 | 350 | 1.862 |

철제 링 내부의 진공 보어 이름은 `Lens1Bore`부터 `Lens5Bore`까지입니다. 각 보어에 연결된 자장 관리자가 지정된 자기장을 적용합니다. 검출면의 설계 배율은 근축 모델로 정하며, 실제 궤적에는 자장에 의한 상 회전과 잔류 발산이 나타납니다.

---

## PNG 이미지 타깃

<img src="docs/coordinate_shape.png"  alt="F 모양 좌표 모음" width=300> 

기본 타깃은 'F형상 텅스텐 패턴'을 사용하여 텅스텐('G4_W')을 구성물질로 사용하며 패턴 물질에서는 전자선이 완전히 차단되어 감지기에서의 형상이 명확하게 보일 수 있도록 설계하였다. 

기본 타깃의 형상이 아닌 복잡한 형태의 이미지 타깃은 [`speaki-3.png`](docs/speaki-3.png)를 사용하며 픽셀 간격은 0.32 mm입니다. 완전 투명한 픽셀은 0번 `G4_Galactic`으로 남깁니다. 나머지 픽셀은 어두운 정도에 불투명도를 곱해 10단계로 나눕니다. 밝은 순서대로 공기, 수소화 리튬, 지방조직(`flesh`), 자당(`sugar`), 탄소, PTFE, 이산화규소, 실리콘, 티타늄, 텅스텐을 배치합니다. 진공 타일을 포함한 모든 타일의 두께는 0.75 µm입니다. 재료 순서는 200 keV에서 측정한 검출기 신호를 따릅니다. [Geant4 재료 데이터베이스](https://geant4.web.cern.ch/documentation/dev/bfad_html/ForApplicationDevelopers/Appendix/materialNames.html)

- 프로그램 코드상의 파일 경로를 수정하였을 때 다른 이미지 파일에 대하여 패턴을 생성할 수 있습니다.

검출기 명암은 각 재료를 지난 전자가 실리콘에 남긴 에너지로 계산합니다. 오프스크린 매크로는 이를 흑백으로 출력하며, 투영된 상은 자기렌즈의 영향으로 회전할 수 있습니다. 형상 뷰어에서는 투명 픽셀에 해당하는 `G4_Galactic` 타일도 같은 빨간색으로 그려져, 타깃 전체가 빨간색 사각형으로 보입니다. [기본 실행의 검출기 영상](docs/speaki_detector.png)

`DetectorConstruction.cc`에서 사용할 타깃 구문 하나의 주석을 풀고, 나머지 두 구문 전체를 `/* ... */`로 묶은 뒤 다시 빌드합니다. 두 이미지 구문에서 사용하는 픽셀 간격, 공통 두께, 재료 목록은 바로 위에서 조정합니다. [DetectorConstruction.cc](src/DetectorConstruction.cc)

| 타깃 구문 | 시편 |
|---|---|
| Target 1 – PNG | 시작할 때 [`pump-1.png`](docs/pump-1.png)의 픽셀을 재료 번호로 변환합니다. |
| Target 2 – saved matrix | 시작할 때 [`speaki-3.matrix`](docs/speaki-3.matrix)를 읽습니다. 첫 줄은 가로·세로 크기이며, 이어지는 100행에 `0`~`10` 재료 번호를 저장합니다. |
| Target 3 – original tungsten F | 기존 윤곽점을 사용해 두께 5 mm의 텅스텐 F 시편을 만듭니다. |

---

## 빌드와 실행

C++17 지원 컴파일러, CMake 3.16 이상, libpng 1.6 이상, 물리 데이터셋을 포함한 Geant4 설치가 필요합니다. Geant4 11.4.2에서 빌드와 배치 매크로를 확인했습니다. 셸에서 Geant4 환경을 설정하거나, `Geant4Config.cmake`가 있는 디렉터리를 `Geant4_DIR`로 지정합니다. [Geant4 설치 안내](https://geant4.web.cern.ch/documentation/dev/ig_html/InstallationGuide/) · [CMake 연동 방법](https://geant4.web.cern.ch/documentation/dev/ig_html/InstallationGuide/buildtools.html)

Geant4 환경이 설정된 Linux 또는 macOS에서 저장소 루트 기준으로 실행합니다.

```sh
mkdir build
cd build
cmake ../build
make
./example
```

CMake가 실행 매크로와 타깃 PNG를 빌드 디렉터리로 복사합니다. `run.mac`는 작업 스레드 2개를 요청하고 1,000개 이벤트를 실행합니다. 배치 모드로만 빌드할 경우 구성 단계에서 `-DWITH_GEANT4_UIVIS=OFF`를 지정하면 UI와 시각화 컴포넌트 검색 요청을 생략할 수 있습니다.

| `build/`에서 실행 | 결과 |
| --- | --- |
| `./example run.mac` | `results.root`에 `target`과 `detector` ntuple을 저장합니다. |
| `./example init_invis.mac` | 형상 겹침을 검사하고 750,000개 이벤트의 에너지 침적을 `detector.csv`와 `speaki_detector.png`로 저장합니다. 기존 F 타깃에서는 150,000개 이벤트를 실행하고 `F_detector.png`를 저장합니다. PNG 출력은 Geant4의 `TSG_OFFSCREEN` 드라이버를 사용합니다. |
| `./example` | 대화형 UI를 시작하고 `init_vis.mac`와 `vis.mac`를 실행합니다. 기본 시각화 매크로는 OpenGL 뷰어를 엽니다. |

대화형 세션에서 `/tracking/storeTrajectory 1`을 실행한 뒤 `/run/beamOn 20`으로 궤적을 확인할 수 있습니다. 두 배치 매크로는 현재 작업 디렉터리에 출력하며 같은 이름의 `results.root`를 사용합니다.

Ntuple의 각 행에는 기하 경계에서 타깃 또는 검출기에 입사한 트랙의 이벤트 ID, 볼륨, 횡좌표(mm), 각도(rad), 운동에너지(MeV), 입자명, 트랙 ID, 부모 ID가 들어갑니다. CSV와 PNG는 실리콘 검출기와 정렬된 `250 × 250 × 1` 메시의 에너지 침적을 나타내며, 기본 횡방향 빈 폭은 2 mm입니다.

---

## 설계값 수정

`DesignColumn()`에서 각 렌즈의 유효 초점거리, 보어의 축 방향 반길이, 철제 링 치수, 최소 보어 반경, 선택적인 F-number를 지정합니다. 전자 에너지, 타깃 조명 반경, 렌즈 사이 여유 간격, 투영 배율도 이 함수에 있습니다. `Lens5`의 초점거리는 `Lens4`의 초점거리와 투영 배율에서 계산됩니다. 값 변경 후 다시 빌드하면 시작 로그에서 렌즈 위치, 자장 세기, 보어 반경, 주평면 오프셋을 확인할 수 있습니다. [DetectorConstruction.cc](src/DetectorConstruction.cc)

F-number를 `std::nullopt`로 두면 지정한 최소 반경과 근축 빔의 외곽을 기준으로 개구를 계산합니다. 예를 들어 초점거리 1550 mm인 `Lens2`에 F-number 3.5를 주면 보어 반경은 약 221.4 mm입니다. 초점거리와 개구 조건, 요소 사이 여유, 투영된 빔이 검출기에 들어오는지를 검증합니다. 조건을 위반한 설계는 Geant4 시작 전에 오류를 출력합니다.

---

## 소스 파일과 함수 연결

```mermaid
flowchart TD
    Main["example.cc"] -->|전체 구조설정| DC["DetectorConstruction.cc"]
    Main -->|동작 설정| AI["ActionInitialization.cc"]
    DC -->|광학렌즈-자기렌즈 변환| TO["TEMOptics.cc"]
    DC -->|렌즈 자기장 형상| ML["MagneticLens.cc"]
    AI --> PG["PrimaryGeneratorAction.cc"]
    AI --> ST["SteppingAction.cc"]
    AI --> RA["RunAction.cc"]
    PG -->|선원 설정 조회| DC
    ST -->|경계 입사 행 추가| AN["G4AnalysisManager"]
    RA -->|측정 데이터 처리, 분석| AN
```

---

| 소스 | 함수와 역할 |
| --- | --- |
| [example.cc](example.cc) | `main()`이 설계를 검증하고 검출기와 액션을 등록합니다. 물리 목록 `FTFP_BERT`를 선택한 뒤 배치 매크로 또는 대화형 UI를 실행합니다. |
| [DetectorConstruction.cc](src/DetectorConstruction.cc) | `DesignColumn()`이 렌즈별 자장과 위치를 계산하고 외곽 광선을 추적해 개구와 배치를 검증합니다. `GetColumn()`은 계산한 `Column`을 보관하며, `GetSourceParameters()`는 여기에서 선원 설정을 읽습니다. |
| [DetectorConstruction.cc](src/DetectorConstruction.cc) | `Construct()`가 형상을 배치하고 스코어링용 검출기 값을 UI 별칭으로 등록합니다. `PrintLensOptics()`는 렌즈 값을 출력합니다. `ConstructSDandField()`는 `AttachLensField()`를 통해 각 보어의 `G4FieldManager`에 `MagneticLens`를 연결합니다. |
| [TEMOptics.cc](src/TEMOptics.cc) | `CalculateMagneticField()`가 피크 자장, Gaussian 폭, 주평면 오프셋을 반환합니다. 내부에서 `MagneticRigidity()`는 자기 강성을, `TraceGaussian()`은 근축 광선의 경로를, `ParallelRayResponse()`는 평행 입사 광선의 출구 응답을 계산합니다. |
| [TEMOptics.cc](src/TEMOptics.cc) | `TraceLens()`가 출구 광선과 보어 안에서 샘플링한 최대 반경을 반환합니다. `CalculateBoreRadius()`가 이 최대 반경을 바탕으로 보어 크기를 계산하거나 검증합니다. |
| [MagneticLens.cc](src/MagneticLens.cc) | 생성자가 `B0`, `sigma`, 렌즈 중심을 저장합니다. Geant4가 추적 중 `GetFieldValue()`를 호출해 해당 좌표에서의 자기장을 계산합니다. |
| [ImageTarget.cc](src/ImageTarget.cc) | `BuildPNGTarget()`은 PNG 픽셀을 재료 번호로 변환하고, `BuildMatrixTarget()`은 저장된 재료 번호를 읽습니다. 두 함수는 같은 배치 코드를 사용하며, 재료마다 하나의 사각 타일을 만들어 해당하는 칸에 반복 배치합니다. |
| [ActionInitialization.cc](src/ActionInitialization.cc) | `Build()`가 선원·스텝·런 액션을 등록합니다. 멀티스레드 실행에서 `BuildForMaster()`가 마스터 런 액션을 등록합니다. |
| [PrimaryGeneratorAction.cc](src/PrimaryGeneratorAction.cc) | 생성자가 Geant4 General Particle Source의 점 위치, 원뿔 반각, 입자 에너지를 설정합니다. `GeneratePrimaries()`가 각 이벤트의 일차 입자 정점을 생성합니다. |
| [SteppingAction.cc](src/SteppingAction.cc) | `UserSteppingAction()`이 `Target`과 `Detector`의 경계 입사를 `G4AnalysisManager`로 기록합니다. |
| [RunAction.cc](src/RunAction.cc) | 생성자가 ntuple 스키마를 정의합니다. `BeginOfRunAction()`이 ROOT 파일을 열고 `EndOfRunAction()`이 결과를 기록한 뒤 닫습니다. |

---

## 자장과 광선 방정식

### 보어의 Gaussian 자장

$L$은 보어의 축 방향 반길이, $U=L/\sigma$는 무차원 절단값, $z_c$는 렌즈 중심입니다. 기본값 $U=4.5$에서는 $\sigma=L/U$이며, 렌즈 중심의 앞뒤 $L$ 범위에 아래 자장을 적용합니다.

$$
B_z(z)=B_0\exp\left[-\frac{(z-z_c)^2}{2\sigma^2}\right],\qquad
B_r(r_\perp,z)=-\frac{r_\perp}{2}\frac{dB_z}{dz}
$$

반경 방향 프린지 자장은 발산 조건 $\nabla\cdot\mathbf{B}=0$을 광축 근처에서 $r_\perp=\sqrt{x^2+y^2}$의 1차 항까지 적용해 구합니다. 코드에서는 $B_x=x(z-z_c)B_z/(2\sigma^2)$와 $B_y=y(z-z_c)B_z/(2\sigma^2)$로 계산합니다. [Nash, *Solenoid Fringe Optics*, SLAC–AP–136, §1](https://inspirehep.net/files/26dd27efcdae7e4fc724569146ce4b52)

### 유효 초점거리에서 피크 자장으로

전자 운동에너지가 $K$일 때 상대론적 운동량은 $pc=\sqrt{K(K+2m_ec^2)}$이고, 자기 강성은 $B\rho=p/\lvert q\rvert$입니다. $s$는 전자 진행 방향 좌표, $r$은 라머 좌표계에서 부호를 가진 횡좌표입니다. 렌즈 중심 기준 무차원 좌표 $u=(s-s_c)/\sigma$를 쓰면 근축 광선 방정식은 다음과 같이 정리됩니다.

$$
\frac{d^2r}{ds^2}+\left(\frac{B_z}{2B\rho}\right)^2r=0
\quad\Longrightarrow\quad
\frac{d^2r}{du^2}+k^2e^{-u^2}r=0,\qquad
k=\frac{B_0\sigma}{2B\rho}.
$$

4차 Runge–Kutta(RK4) 적분은 광선을 $-U$에서 $+U$까지 진행시킵니다. 높이 $r_0$의 평행 광선에 대해 출구 높이와 기울기로 광선 전달 행렬 $M$의 두 원소를 구합니다.

$$
A=\frac{r_{\mathrm{out}}}{r_0},\qquad
C=\frac{(dr/ds)_{\mathrm{out}}}{r_0},\qquad
f=-\frac{1}{C}.
$$

계산기는 집속력 $-C$가 처음 최대가 되는 지점을 찾습니다. 자장이 0인 지점부터 그 최대점 사이에서 이분 탐색으로 $C=-1/f$를 만족하는 $k$를 구해 $B_0=2B\rho k/\sigma$로 환산합니다. 대칭 자장의 전달 행렬은 얇은 렌즈 양쪽에 길이 $h=f(1-A)$의 자유 전파를 둔 행렬과 같습니다. 주평면 오프셋은 $\Delta=L-h$이며, 앞뒤 주평면은 각각 $z_c+\Delta$, $z_c-\Delta$에 있습니다. [Khan과 Jagannathan, 축대칭 자기 전자렌즈, §§4–6](https://arxiv.org/abs/2009.13943) · [Wandell, 유효 및 후초점거리](https://wandell.github.io/FISE-git/chapters/optics-06-morelenses.html#effective-and-back-focal-lengths)

약한 렌즈에서는 자장 내부의 광선 높이를 거의 일정하다고 두면 다음 근사식을 얻습니다.

$$
\frac{1}{f} \approx \frac{B_0^2 \sigma \sqrt{\pi} \mathrm{erf}(U)}{4(B\rho)^2}.
$$

현재 계산기는 보어 안에서 높이가 변하는 광선을 적분해 자장을 맞춥니다. [TEMOptics.cc의 유도 주석](src/TEMOptics.cc)

### 컬럼 결상과 개구

`Lens2`와 `Lens3`는 초점을 공유해 평행 조명 빔의 반경을 $f_3/f_2$배로 줄입니다. `Lens4`와 `Lens5`도 초점을 공유하며 배율의 절댓값은 $m=f_5/f_4$입니다. $a$와 $b$를 타깃과 검출기에서 각 주평면까지의 거리로 잡으면, 근축 근사에서 검출면의 광선 위치가 입사 기울기에 의존하지 않도록 다음 결상 조건을 적용합니다.

$$
M_{12}=f_4+f_5-ma-\frac{b}{m}=0.
$$

F-number $N=f/D$를 지정했을 때 보어 직경이 $D$이면 반경은 $R=f/(2N)$입니다. 자동 설정에서는 $R=\max(R_{\min},\,1.2R_{\mathrm{beam}}+5\,\mathrm{mm})$입니다. $R_{\mathrm{beam}}$은 해당 보어에서 외곽 광선을 추적해 얻은 최대 샘플 반경입니다. [배치 계산](src/DetectorConstruction.cc) · [광학 계산](src/TEMOptics.cc)

---

## 출처

- 프로그램은 [Geant4 튜토리얼 예제 `examplekorea`](https://github.com/asytov00/examplekorea)의 코드 구조를 바탕으로 합니다. (13th International Geant4 Tutorial in Korea 2026 (November 30, 2026 - December 4, 2026))

- 프로그램작성시, 주석문 및 코드의 간결화는 codex의 도움을 받았습니다.

- 타겟 이미지 예시로 사용된 speaki-3.png 는 EPIDGames InC.의 "Trickcal re:vive" 의 이미지를 사용하였습니다.
