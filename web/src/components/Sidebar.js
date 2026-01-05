import React, { useState, useEffect } from 'react';
import { NavLink, useNavigate } from 'react-router-dom';
import {
  MdHome,
  MdOutlineMeetingRoom,
  MdDevices,
  MdOutlinePeople,
  MdOutlineBarChart,
  MdOutlineSettings,
  MdExitToApp,
  MdWifiTethering
} from 'react-icons/md';

const Sidebar = () => {
  const navigate = useNavigate();
  const [user, setUser] = useState({ fullName: "Kristin", avatarUrl: "https: