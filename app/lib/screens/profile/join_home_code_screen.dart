import 'package:flutter/material.dart';

class JoinHomeCodeScreen extends StatefulWidget {
  const JoinHomeCodeScreen({super.key});

  @override
  State<JoinHomeCodeScreen> createState() => _JoinHomeCodeScreenState();
}

class _JoinHomeCodeScreenState extends State<JoinHomeCodeScreen> {
  final TextEditingController _codeController = TextEditingController(text: "G2V5B0X9");

  void _handleJoin() {
    