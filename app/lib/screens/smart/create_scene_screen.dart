import 'package:flutter/material.dart';

class CreateSceneScreen extends StatefulWidget {
  const CreateSceneScreen({super.key});

  @override
  State<CreateSceneScreen> createState() => _CreateSceneScreenState();
}

class _CreateSceneScreenState extends State<CreateSceneScreen> {
  final List<Map<String, dynamic>> _conditions = [
    {
      'icon': Icons.thermostat,
      'color': Colors.red,
      'title': 'Temperature: > 20°C',
      'subtitle': 'New York City',
    }
  ];

  void _showAddConditionBottomSheet() {
    showModalBottomSheet(
      context: context,
      isScrollControlled: true,
      shape: const RoundedRectangleBorder(
        borderRadius: BorderRadius.vertical(top: Radius.circular(20)),
      ),
      builder: (context) {
        return DraggableScrollableSheet(
          initialChildSize: 0.9,
          minChildSize: 0.5,
          maxChildSize: 0.95,
          expand: false,
          builder: (context, scrollController) {
            return Column(
              children: [
                const SizedBox(height: 12),
                Container(
                  width: 40,
                  height: 4,
                  decoration: BoxDecoration(
                    color: Colors.grey[300],
                    borderRadius: BorderRadius.circular(2),
                  ),
                ),
                const SizedBox(height: 16),
                const Text(
                  "Add Condition",
                  style: TextStyle(fontSize: 18, fontWeight: FontWeight.bold),
                ),
                const SizedBox(height: 16),
                 Expanded(
                  child: ListView(
                    controller: scrollController,
                    children: [
                      _buildConditionOption(
                        icon: Icons.touch_app,
                        iconColor: Colors.blueAccent,
                        title: "Tap-to-Run",
                         onTap: _addMockCondition,
                      ),
                      _buildDivider(),
                      _buildConditionOption(
                        icon: Icons.wb_sunny_outlined,
                        iconColor: Colors.orange,
                        title: "When Weather Changes",
                        onTap: _addMockCondition,
                         hasArrow: true,
                      ),
                      _buildDivider(),
                      _buildConditionOption(
                        icon: Icons.location_on,
                        iconColor: Colors.redAccent,
                        title: "When Location Changes",
                        onTap: _addMockCondition,
                         hasArrow: true,
                      ),
                      _buildDivider(),
                      _buildConditionOption(
                        icon: Icons.access_time_filled,
                        iconColor: Colors.green,
                        title: "Schedule Time",
                        onTap: _addMockCondition,
                         hasArrow: true,
                      ),
                      _buildDivider(),
                      _buildConditionOption(
                        icon: Icons.business_center,
                        iconColor: Colors.blue,
                        title: "When Device Status Changes",
                        onTap: _addMockCondition,
                         hasArrow: true,
                      ),
                      _buildDivider(),
                      _buildConditionOption(
                        icon: Icons.verified_user,
                        iconColor: Colors.purple,
                        title: "Change Arm Mode",
                        onTap: _addMockCondition,
                         hasArrow: true,
                      ),
                      _buildDivider(),
                      _buildConditionOption(
                        icon: Icons.access_alarm,
                        iconColor: Colors.red,
                        title: "When Alarm Triggered",
                        onTap: _addMockCondition,
                         hasArrow: true,
                      ),
                      const SizedBox(height: 40),
                    ],
                  ),
                ),
              ],
            );
          },
        );
      },
    );
  }

  void _addMockCondition() {
    Navigator.pop(context); 