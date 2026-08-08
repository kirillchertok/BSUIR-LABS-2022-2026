import React from "react";
import AuthForm from "../components/AuthForm";

export default function LoginPage() {
  return (
    <div className="min-h-[calc(100vh-64px)] flex items-center justify-center px-4 py-12 bg-gradient-to-b from-secondary to-background">
      <div className="w-full max-w-md">
        <AuthForm />
      </div>
    </div>
  );
}
