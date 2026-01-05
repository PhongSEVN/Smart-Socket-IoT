import 'package:flutter/material.dart';
import 'package:smooth_page_indicator/smooth_page_indicator.dart';
import '../../screens/auth/welcome_screen.dart';

class OnboardingScreen extends StatefulWidget {
  const OnboardingScreen({super.key});

  @override
  State<OnboardingScreen> createState() => _OnboardingScreenState();
}

class _OnboardingScreenState extends State<OnboardingScreen> {
  final PageController _controller = PageController();
  bool isLastPage = false;

  final List<Map<String, String>> _pages = [
    {
      "image": "assets/images/intro1.png",
      "title": "Empower Your Home,\nSimplify Your Life",
      "desc":
          "Transform your living space into a smarter, more connected home with Smartify. \nAll at your fingertips"
    },
    {
      "image": "assets/images/intro2.png",
      "title": "Effortless Control,\nAutomate & Secure",
      "desc":
          "Smartify empowers you to control your devices, & automate your routines. Embrace a world where your home apdapts to your needs"
    },
    {
      "image": "assets/images/intro3.png",
      "title": "Efficiency that Saves,\nComfort that Lasts",
      "desc":
          "Take control of your home's energy usage, set preferences, and enjoys a space that adapts to your needs while saving power."
    },
  ];

  @override
  Widget build(BuildContext context) {
    double screenHeight = MediaQuery.of(context).size.height;
    double screenWidth = MediaQuery.of(context).size.width;

    return Scaffold(
      backgroundColor: const Color(0xFF4B68FF),
      body: SafeArea(
        bottom: true, // 👈 CHỈ DÒNG NÀY LÀ QUAN TRỌNG
        child: Stack(
          children: [
            // --- PAGEVIEW ---
            PageView.builder(
              controller: _controller,
              itemCount: _pages.length,
              onPageChanged: (index) {
                setState(() => isLastPage = index == _pages.length - 1);
              },
              itemBuilder: (context, index) {
                return Stack(
                  alignment: Alignment.topCenter,
                  children: [
                    // ẢNH
                    Positioned(
                      top: screenHeight * 0.04,
                      left: 0,
                      right: 0,
                      height: screenHeight * 0.8,
                      child: Padding(
                        padding: const EdgeInsets.symmetric(horizontal: 10),
                        child: Image.asset(
                          _pages[index]["image"]!,
                          fit: BoxFit.fitHeight,
                        ),
                      ),
                    ),

                    // KHỐI TRẮNG
                    Positioned(
                      bottom: 0,
                      left: 0,
                      right: 0,
                      height: screenHeight * 0.49,
                      child: ClipPath(
                        clipper: CurveClipper(),
                        child: Container(
                          color: Colors.white,
                          padding: const EdgeInsets.fromLTRB(30, 80, 20, 100),
                          child: Column(
                            children: [
                              Text(
                                _pages[index]["title"]!,
                                textAlign: TextAlign.center,
                                style: const TextStyle(
                                  fontSize: 30,
                                  fontWeight: FontWeight.bold,
                                  color: Colors.black87,
                                  height: 1.2,
                                ),
                              ),
                              const SizedBox(height: 20),
                              Text(
                                _pages[index]["desc"]!,
                                textAlign: TextAlign.center,
                                style: const TextStyle(
                                  fontSize: 16,
                                  fontWeight: FontWeight.w600,
                                  color: Colors.grey,
                                  height: 1.5,
                                ),
                              ),
                            ],
                          ),
                        ),
                      ),
                    ),
                  ],
                );
              },
            ),

            // --- NÚT + INDICATOR ---
            Positioned(
              bottom: 30, // giữ nguyên
              left: 20,
              right: 20,
              child: Column(
                children: [
                  SmoothPageIndicator(
                    controller: _controller,
                    count: 3,
                    effect: const WormEffect(
                      dotHeight: 8,
                      dotWidth: 8,
                      activeDotColor: Color(0xFF405FF2),
                      dotColor: Color(0xFFE0E0E0),
                    ),
                  ),
                  const SizedBox(height: 25),

                  isLastPage
                      ? ElevatedButton(
                          onPressed: () {
                            Navigator.pushReplacement(
                              context,
                              MaterialPageRoute(
                                  builder: (_) => const WelcomeScreen()),
                            );
                          },
                          style: ElevatedButton.styleFrom(
                            backgroundColor: const Color(0xFF405FF2),
                            shape: RoundedRectangleBorder(
                                borderRadius: BorderRadius.circular(30)),
                            minimumSize:
                                const Size(double.infinity, 55),
                            elevation: 0,
                          ),
                          child: const Text(
                            "Let's Get Started",
                            style: TextStyle(
                                fontSize: 18,
                                color: Colors.white,
                                fontWeight: FontWeight.bold),
                          ),
                        )
                      : Row(
                          children: [
                            Expanded(
                              child: ElevatedButton(
                                onPressed: () {
                                  Navigator.pushReplacement(
                                    context,
                                    MaterialPageRoute(
                                        builder: (_) =>
                                            const WelcomeScreen()),
                                  );
                                },
                                style: ElevatedButton.styleFrom(
                                  backgroundColor:
                                      const Color(0xFFEEF2FF),
                                  foregroundColor:
                                      const Color(0xFF405FF2),
                                  shape: RoundedRectangleBorder(
                                      borderRadius:
                                          BorderRadius.circular(30)),
                                  minimumSize:
                                      const Size(double.infinity, 55),
                                  elevation: 0,
                                ),
                                child: const Text(
                                  "Skip",
                                  style: TextStyle(
                                      fontSize: 16,
                                      fontWeight: FontWeight.bold),
                                ),
                              ),
                            ),
                            const SizedBox(width: 20),
                            Expanded(
                              child: ElevatedButton(
                                onPressed: () {
                                  _controller.nextPage(
                                    duration:
                                        const Duration(milliseconds: 500),
                                    curve: Curves.easeInOut,
                                  );
                                },
                                style: ElevatedButton.styleFrom(
                                  backgroundColor:
                                      const Color(0xFF405FF2),
                                  foregroundColor: Colors.white,
                                  shape: RoundedRectangleBorder(
                                      borderRadius:
                                          BorderRadius.circular(30)),
                                  minimumSize:
                                      const Size(double.infinity, 55),
                                  elevation: 0,
                                ),
                                child: const Text(
                                  "Continue",
                                  style: TextStyle(
                                      fontSize: 16,
                                      fontWeight: FontWeight.bold),
                                ),
                              ),
                            ),
                          ],
                        ),
                ],
              ),
            ),
          ],
        ),
      ),
    );
  }
}

class CurveClipper extends CustomClipper<Path> {
  @override
  Path getClip(Size size) {
    Path path = Path();
    path.moveTo(0, 0);
    path.quadraticBezierTo(
      size.width / 2,
      100,
      size.width,
      0,
    );
    path.lineTo(size.width, size.height);
    path.lineTo(0, size.height);
    path.close();
    return path;
  }

  @override
  bool shouldReclip(CustomClipper<Path> oldClipper) => false;
}
