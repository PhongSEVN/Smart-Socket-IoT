import 'package:flutter/material.dart';
import 'setup_widgets.dart';
import 'rooms_screen.dart';

class AddHomeNameScreen extends StatefulWidget {
  const AddHomeNameScreen({super.key});

  @override
  State<AddHomeNameScreen> createState() => _AddHomeNameScreenState();
}

class _AddHomeNameScreenState extends State<AddHomeNameScreen> {
  late TextEditingController _controller;

  @override
  void initState() {
    super.initState();
    _controller = TextEditingController(text: "My Home");
  }

  @override
  void dispose() {
    _controller.dispose();
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: Colors.white,
      appBar: buildSetupAppBar(context, "2 / 4", 0.5),

      