import React from 'react';
import { MdSearch, MdNotificationsNone, MdInfoOutline, MdPalette } from 'react-icons/md';

const Header = ({ title }) => {
  return (
    <>
       { }
    </>
  );
};

const styles = {
  header: {
    display: 'flex',
    justifyContent: 'space-between',
    alignItems: 'center',
    marginBottom: '30px',
    padding: '10px 0',
    backdropFilter: 'blur(20px)',
  },
  breadcrumb: {
    display: 'flex',
    flexDirection: 'column',
  },
  path: {
    fontSize: '14px',
    color: '#707EAE',
    margin: 0,
    marginBottom: '5px'
  },
  pageTitle: {
    fontSize: '34px',
    fontWeight: 700,
    color: 'var(--color-secondary)',
    margin: 0
  },
  controls: {
    display: 'flex',
    alignItems: 'center',
    background: '#f4f5f7f6', 