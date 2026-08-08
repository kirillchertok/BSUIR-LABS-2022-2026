import React from "react";
import { Link } from "react-router-dom";
import { Music, Users, Headphones, Lock, ArrowRight } from "lucide-react";

export default function Welcome() {
  return (
    <div className="min-h-[calc(100vh-64px)] bg-gradient-to-b from-background via-secondary to-background">
      <div className="max-w-7xl mx-auto px-4 sm:px-6 lg:px-8 py-12">
        {/* Hero Section */}
        <div className="text-center mb-16">
          <div className="inline-flex items-center justify-center w-16 h-16 rounded-lg bg-primary/10 mb-6">
            <Music className="w-8 h-8 text-primary" />
          </div>
          <h1 className="text-4xl md:text-5xl font-bold text-foreground mb-4">
            Streaming Service
          </h1>
          <p className="text-lg text-muted mb-8">
            A modern music streaming experience with cutting-edge features
          </p>
          <div className="flex flex-col sm:flex-row gap-4 justify-center">
            <Link
              to="/login"
              className="inline-flex items-center justify-center gap-2 px-6 py-3 bg-primary text-primary-foreground rounded-lg font-medium hover:opacity-90 transition-opacity"
            >
              Get Started
              <ArrowRight className="w-4 h-4" />
            </Link>
            <Link
              to="/tracks"
              className="inline-flex items-center justify-center gap-2 px-6 py-3 border border-border rounded-lg font-medium text-foreground hover:bg-secondary transition-colors"
            >
              Browse Tracks
            </Link>
          </div>
        </div>

        {/* Features Grid */}
        <div className="grid md:grid-cols-2 lg:grid-cols-4 gap-6">
          <div className="bg-card border border-border rounded-lg p-6">
            <div className="inline-flex items-center justify-center w-12 h-12 rounded-lg bg-primary/10 mb-4">
              <Lock className="w-6 h-6 text-primary" />
            </div>
            <h3 className="font-semibold text-foreground mb-2">Secure Auth</h3>
            <p className="text-sm text-muted">
              Email/password authentication with JWT tokens
            </p>
          </div>

          <div className="bg-card border border-border rounded-lg p-6">
            <div className="inline-flex items-center justify-center w-12 h-12 rounded-lg bg-primary/10 mb-4">
              <Headphones className="w-6 h-6 text-primary" />
            </div>
            <h3 className="font-semibold text-foreground mb-2">Stream Audio</h3>
            <p className="text-sm text-muted">
              High-quality audio streaming directly from database
            </p>
          </div>

          <div className="bg-card border border-border rounded-lg p-6">
            <div className="inline-flex items-center justify-center w-12 h-12 rounded-lg bg-primary/10 mb-4">
              <Music className="w-6 h-6 text-primary" />
            </div>
            <h3 className="font-semibold text-foreground mb-2">Playlists</h3>
            <p className="text-sm text-muted">
              Create and manage your personalized music collections
            </p>
          </div>

          <div className="bg-card border border-border rounded-lg p-6">
            <div className="inline-flex items-center justify-center w-12 h-12 rounded-lg bg-primary/10 mb-4">
              <Users className="w-6 h-6 text-primary" />
            </div>
            <h3 className="font-semibold text-foreground mb-2">Community</h3>
            <p className="text-sm text-muted">
              Explore artists and track your listening activity
            </p>
          </div>
        </div>

        {/* How it Works */}
        <div className="mt-16 bg-card border border-border rounded-lg p-8">
          <h2 className="text-2xl font-bold text-foreground mb-6">
            How It Works
          </h2>
          <div className="grid md:grid-cols-3 gap-8">
            <div className="flex flex-col items-center text-center">
              <div className="flex items-center justify-center w-10 h-10 rounded-full bg-primary text-primary-foreground font-bold mb-4">
                1
              </div>
              <h3 className="font-semibold text-foreground mb-2">Sign Up</h3>
              <p className="text-sm text-muted">
                Create your account with email and password
              </p>
            </div>
            <div className="flex flex-col items-center text-center">
              <div className="flex items-center justify-center w-10 h-10 rounded-full bg-primary text-primary-foreground font-bold mb-4">
                2
              </div>
              <h3 className="font-semibold text-foreground mb-2">Explore</h3>
              <p className="text-sm text-muted">
                Browse and discover amazing music and artists
              </p>
            </div>
            <div className="flex flex-col items-center text-center">
              <div className="flex items-center justify-center w-10 h-10 rounded-full bg-primary text-primary-foreground font-bold mb-4">
                3
              </div>
              <h3 className="font-semibold text-foreground mb-2">Enjoy</h3>
              <p className="text-sm text-muted">
                Stream your favorite tracks and earn rewards
              </p>
            </div>
          </div>
        </div>
      </div>
    </div>
  );
}
